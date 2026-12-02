from __future__ import annotations

import os
import sqlite3
from decimal import Decimal, InvalidOperation, ROUND_HALF_UP
from pathlib import Path
from typing import Any

from flask import Flask, abort, flash, g, redirect, render_template, request, url_for


BASE_DIR = Path(__file__).resolve().parent
DATABASE = Path(os.environ.get("BANK_DATABASE", BASE_DIR / "bank.db"))
DEFAULT_BANK_NAME = "Global Bank of Berenga"

app = Flask(__name__)
app.config["SECRET_KEY"] = os.environ.get(
    "SECRET_KEY", "local-demo-change-this-before-deploying"
)


def get_db() -> sqlite3.Connection:
    if "db" not in g:
        DATABASE.parent.mkdir(parents=True, exist_ok=True)
        g.db = sqlite3.connect(DATABASE)
        g.db.row_factory = sqlite3.Row
        g.db.execute("PRAGMA foreign_keys = ON")
    return g.db


@app.teardown_appcontext
def close_db(_error: BaseException | None = None) -> None:
    del _error
    db = g.pop("db", None)
    if db is not None:
        db.close()


def init_db() -> None:
    db = get_db()
    db.executescript(
        """
        CREATE TABLE IF NOT EXISTS accounts (
            account_number TEXT PRIMARY KEY,
            holder_name TEXT NOT NULL,
            account_type TEXT NOT NULL CHECK (account_type IN ('savings', 'current')),
            balance_cents INTEGER NOT NULL,
            interest_rate REAL NOT NULL DEFAULT 0,
            minimum_balance_cents INTEGER NOT NULL DEFAULT 0,
            overdraft_limit_cents INTEGER NOT NULL DEFAULT 0,
            created_at TEXT NOT NULL DEFAULT (datetime('now', 'localtime'))
        );
        CREATE TABLE IF NOT EXISTS transactions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            kind TEXT NOT NULL,
            from_account TEXT REFERENCES accounts(account_number),
            to_account TEXT REFERENCES accounts(account_number),
            amount_cents INTEGER NOT NULL,
            created_at TEXT NOT NULL DEFAULT (datetime('now', 'localtime'))
        );
        CREATE TABLE IF NOT EXISTS settings (
            key TEXT PRIMARY KEY,
            value TEXT NOT NULL
        );
        INSERT OR IGNORE INTO settings (key, value)
        VALUES ('bank_name', 'Global Bank of Berenga');
        """
    )
    db.commit()


def parse_money(value: str, label: str = "Amount", allow_zero: bool = False) -> int:
    try:
        amount = Decimal(value.strip()).quantize(
            Decimal("0.01"), rounding=ROUND_HALF_UP
        )
    except (InvalidOperation, AttributeError):
        raise ValueError(f"{label} must be a valid amount.") from None
    if not amount.is_finite() or amount < 0 or (amount == 0 and not allow_zero):
        requirement = "zero or greater" if allow_zero else "greater than zero"
        raise ValueError(f"{label} must be {requirement}.")
    return int(amount * 100)


def get_account(account_number: str) -> sqlite3.Row:
    account = get_db().execute(
        "SELECT * FROM accounts WHERE account_number = ?",
        (account_number.strip(),),
    ).fetchone()
    if account is None:
        abort(404)
    return account


def can_withdraw(account: sqlite3.Row, amount_cents: int) -> bool:
    remaining = account["balance_cents"] - amount_cents
    if account["account_type"] == "savings":
        return remaining >= account["minimum_balance_cents"]
    return remaining >= -account["overdraft_limit_cents"]


@app.template_filter("money")
def money(cents: int | None) -> str:
    return f"Rs. {(cents or 0) / 100:,.2f}"


@app.template_filter("titlecase")
def titlecase(value: str) -> str:
    return value.title()


@app.get("/")
def dashboard() -> str:
    db = get_db()
    accounts = db.execute(
        "SELECT * FROM accounts ORDER BY created_at DESC, account_number"
    ).fetchall()
    summary = db.execute(
        """
        SELECT COUNT(*) AS account_count,
               COALESCE(SUM(balance_cents), 0) AS total_balance,
               COALESCE(SUM(CASE WHEN account_type = 'savings' THEN 1 ELSE 0 END), 0)
                   AS savings_count,
               COALESCE(SUM(CASE WHEN account_type = 'current' THEN 1 ELSE 0 END), 0)
                   AS current_count
        FROM accounts
        """
    ).fetchone()
    transactions = db.execute(
        """
        SELECT t.*,
               sender.holder_name AS sender_name,
               receiver.holder_name AS receiver_name
        FROM transactions AS t
        LEFT JOIN accounts AS sender ON sender.account_number = t.from_account
        LEFT JOIN accounts AS receiver ON receiver.account_number = t.to_account
        ORDER BY t.id DESC
        LIMIT 8
        """
    ).fetchall()
    bank_name = db.execute(
        "SELECT value FROM settings WHERE key = 'bank_name'"
    ).fetchone()["value"]
    return render_template(
        "index.html",
        accounts=accounts,
        summary=summary,
        transactions=transactions,
        bank_name=bank_name,
    )


@app.post("/accounts")
def create_account():
    account_number = request.form.get("account_number", "").strip()
    holder_name = request.form.get("holder_name", "").strip()
    account_type = request.form.get("account_type", "").strip()
    db = get_db()

    try:
        if not account_number or len(account_number) > 40:
            raise ValueError("Enter an account number of up to 40 characters.")
        if not holder_name or len(holder_name) > 100:
            raise ValueError("Enter an account holder name of up to 100 characters.")
        if account_type not in {"savings", "current"}:
            raise ValueError("Choose a valid account type.")

        balance_cents = parse_money(
            request.form.get("balance", ""), "Balance", allow_zero=True
        )
        interest_rate = 0.0
        minimum_balance_cents = 0
        overdraft_limit_cents = 0
        if account_type == "savings":
            interest_rate = float(request.form.get("interest_rate", ""))
            minimum_balance_cents = parse_money(
                request.form.get("minimum_balance", ""),
                "Minimum balance",
                allow_zero=True,
            )
            if interest_rate < 0 or not Decimal(str(interest_rate)).is_finite():
                raise ValueError("Interest rate cannot be negative.")
            if balance_cents < minimum_balance_cents:
                raise ValueError("Initial balance must meet the minimum balance.")
        else:
            overdraft_limit_cents = parse_money(
                request.form.get("overdraft_limit", ""),
                "Overdraft limit",
                allow_zero=True,
            )

        db.execute(
            """
            INSERT INTO accounts (
                account_number, holder_name, account_type, balance_cents,
                interest_rate, minimum_balance_cents, overdraft_limit_cents
            ) VALUES (?, ?, ?, ?, ?, ?, ?)
            """,
            (
                account_number,
                holder_name,
                account_type,
                balance_cents,
                interest_rate,
                minimum_balance_cents,
                overdraft_limit_cents,
            ),
        )
        db.commit()
        flash(f"{account_type.title()} account created successfully.", "success")
    except ValueError as error:
        db.rollback()
        flash(str(error), "error")
    except sqlite3.IntegrityError:
        db.rollback()
        flash("That account number already exists.", "error")
    return redirect(url_for("dashboard"))


@app.post("/accounts/<account_number>/deposit")
def deposit(account_number: str):
    account = get_account(account_number)
    try:
        amount = parse_money(request.form.get("amount", ""))
        db = get_db()
        db.execute(
            "UPDATE accounts SET balance_cents = balance_cents + ? WHERE account_number = ?",
            (amount, account["account_number"]),
        )
        db.execute(
            "INSERT INTO transactions (kind, to_account, amount_cents) VALUES ('deposit', ?, ?)",
            (account["account_number"], amount),
        )
        db.commit()
        flash(f"Deposit of {money(amount)} completed.", "success")
    except ValueError as error:
        flash(str(error), "error")
    return redirect(url_for("dashboard"))


@app.post("/accounts/<account_number>/withdraw")
def withdraw(account_number: str):
    account = get_account(account_number)
    account_number = account["account_number"]
    try:
        amount = parse_money(request.form.get("amount", ""))
        if not can_withdraw(account, amount):
            raise ValueError("Withdrawal would exceed this account's available limit.")
        db = get_db()
        db.execute(
            "UPDATE accounts SET balance_cents = balance_cents - ? WHERE account_number = ?",
            (amount, account_number),
        )
        db.execute(
            "INSERT INTO transactions (kind, from_account, amount_cents) VALUES ('withdrawal', ?, ?)",
            (account_number, amount),
        )
        db.commit()
        flash(f"Withdrawal of {money(amount)} completed.", "success")
    except ValueError as error:
        get_db().rollback()
        flash(str(error), "error")
    return redirect(url_for("dashboard"))


@app.post("/transfer")
def transfer():
    sender_number = request.form.get("from_account", "").strip()
    receiver_number = request.form.get("to_account", "").strip()
    db = get_db()
    try:
        if not sender_number or not receiver_number or sender_number == receiver_number:
            raise ValueError("Choose two different accounts.")
        sender = get_account(sender_number)
        get_account(receiver_number)
        amount = parse_money(request.form.get("amount", ""))
        if not can_withdraw(sender, amount):
            raise ValueError("Transfer exceeds the sender's available limit.")
        with db:
            db.execute(
                "UPDATE accounts SET balance_cents = balance_cents - ? WHERE account_number = ?",
                (amount, sender_number),
            )
            db.execute(
                "UPDATE accounts SET balance_cents = balance_cents + ? WHERE account_number = ?",
                (amount, receiver_number),
            )
            db.execute(
                """
                INSERT INTO transactions (kind, from_account, to_account, amount_cents)
                VALUES ('transfer', ?, ?, ?)
                """,
                (sender_number, receiver_number, amount),
            )
        flash(f"Transfer of {money(amount)} completed.", "success")
    except ValueError as error:
        db.rollback()
        flash(str(error), "error")
    return redirect(url_for("dashboard"))


@app.post("/accounts/<account_number>/interest")
def calculate_interest(account_number: str):
    account = get_account(account_number)
    if account["account_type"] == "current":
        flash("Current accounts do not earn interest.", "info")
    else:
        interest_cents = int(
            (
                Decimal(account["balance_cents"])
                * Decimal(str(account["interest_rate"]))
                / Decimal(100)
            ).quantize(Decimal("1"), rounding=ROUND_HALF_UP)
        )
        flash(
            f"Estimated interest for {account['holder_name']}: {money(interest_cents)}.",
            "info",
        )
    return redirect(url_for("dashboard"))


@app.post("/settings/bank-name")
def change_bank_name():
    bank_name = request.form.get("bank_name", "").strip()
    if not bank_name or len(bank_name) > 80:
        flash("Enter a bank name of up to 80 characters.", "error")
    else:
        db = get_db()
        db.execute(
            "UPDATE settings SET value = ? WHERE key = 'bank_name'", (bank_name,)
        )
        db.commit()
        flash("Bank name updated.", "success")
    return redirect(url_for("dashboard"))


@app.errorhandler(404)
def not_found(_error: Any):
    del _error
    flash("The requested account could not be found.", "error")
    return redirect(url_for("dashboard"))


with app.app_context():
    init_db()


if __name__ == "__main__":
    app.run(debug=os.environ.get("FLASK_DEBUG") == "1")
