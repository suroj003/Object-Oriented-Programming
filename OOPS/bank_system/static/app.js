const accountType = document.querySelector("#accountType");
const savingsFields = document.querySelector("#savingsFields");
const currentFields = document.querySelector("#currentFields");

function updateAccountFields() {
  const isSavings = accountType.value === "savings";
  savingsFields.hidden = !isSavings;
  currentFields.hidden = isSavings;
  savingsFields.querySelectorAll("input").forEach((input) => {
    input.disabled = !isSavings;
  });
  currentFields.querySelectorAll("input").forEach((input) => {
    input.disabled = isSavings;
  });
}

accountType.addEventListener("change", updateAccountFields);
updateAccountFields();

document.querySelectorAll("[data-open-dialog]").forEach((button) => {
  button.addEventListener("click", () => {
    document.getElementById(button.dataset.openDialog).showModal();
  });
});

document.querySelectorAll("[data-close-dialog]").forEach((button) => {
  button.addEventListener("click", () => button.closest("dialog").close());
});

document.querySelectorAll(".modal").forEach((dialog) => {
  dialog.addEventListener("click", (event) => {
    if (event.target === dialog) dialog.close();
  });
});

const transactionDialog = document.querySelector("#transactionDialog");
const transactionForm = document.querySelector("#transactionForm");
document.querySelectorAll("[data-action]").forEach((button) => {
  button.addEventListener("click", () => {
    const action = button.dataset.action;
    const isDeposit = action === "deposit";
    transactionForm.action = `/accounts/${encodeURIComponent(button.dataset.account)}/${action}`;
    document.querySelector("#transactionKicker").textContent = isDeposit
      ? "ADD MONEY"
      : "MOVE MONEY";
    document.querySelector("#transactionTitle").textContent = isDeposit
      ? "Make a deposit"
      : "Make a withdrawal";
    document.querySelector("#transactionDescription").textContent = isDeposit
      ? "Add money to this account."
      : "Withdraw money from this account.";
    document.querySelector("#transactionSubmit").innerHTML = isDeposit
      ? 'Deposit <span>→</span>'
      : 'Withdraw <span>→</span>';
    transactionDialog.showModal();
  });
});

const accountSearch = document.querySelector("#accountSearch");
const accountRows = [...document.querySelectorAll(".account-row")];
const noResults = document.querySelector("#noResults");
accountSearch.addEventListener("input", () => {
  const query = accountSearch.value.trim().toLowerCase();
  let visibleRows = 0;
  accountRows.forEach((row) => {
    const matches = row.dataset.search.includes(query);
    row.hidden = !matches;
    if (matches) visibleRows += 1;
  });
  noResults.hidden = visibleRows !== 0 || accountRows.length === 0;
});

document.querySelector("#currentDate").textContent = new Intl.DateTimeFormat(
  undefined,
  { weekday: "short", month: "short", day: "numeric" },
).format(new Date());
