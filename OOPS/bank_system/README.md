# Global Bank of Berenga

A local Flask and SQLite web version of the C++ banking system in `project.cpp`.
It supports savings and current accounts, deposits, withdrawals, transfers,
interest estimates, account search, transaction history, and changing the bank
name. Account balances and transactions persist in `bank.db`.

## Run locally

From this folder, create and activate a virtual environment, then install the
dependency:

```powershell
python -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
python app.py
```

Open <http://127.0.0.1:5000>. The SQLite database is created automatically the
first time the app starts. Set `BANK_DATABASE` to use another database file.

This is an educational, local demo—not production banking software. It has no
authentication, authorization, or production-grade security controls. Before
deploying, set a private `SECRET_KEY`, disable debug mode, and add appropriate
security and operational safeguards.
