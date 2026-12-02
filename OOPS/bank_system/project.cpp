#include<bits/stdc++.h>
using namespace std;

class BankAccount{
    string accountNumber;
    string accountHolderName;
    double balance;

    static int totalAccounts;
    static string bankName;

    bool active;

    public:

    BankAccount(string accountNumber, string accountHolderName, double balance) {
        this->accountNumber = accountNumber;
        this->accountHolderName = accountHolderName;
        this->balance = balance;
        this->active = true;

        totalAccounts++;
    }

    // checking account is active or not
    bool isActive(){
        return active;
    }

    // common deposit function
    void deposit(double amount) {
        if(!active){
            cout << "Account is inactive." << endl;
            return;
        }

        if(amount <= 0){
            cout << "Invalid amount." << endl;
            return;
        }

        balance += amount;

        cout << "Deposited: RS." << amount << endl;
        cout << "New balance: RS." << balance << endl;
    }

    // checking withdrawal condition
    virtual bool canWithdraw(double amount) {
        return amount > 0 && amount <= balance;
    }

    virtual bool withdraw(double amount) {
        if(!active){
            cout << "Account is inactive." << endl;
            return false;
        }

        if(!canWithdraw(amount)){
            cout << "Withdrawal failed." << endl;
            return false;
        }

        balance -= amount;

        cout << "Withdrawn: RS." << amount << endl;
        cout << "New balance: RS." << balance << endl;

        return true;
    }

    // displaying account details
    virtual void displayAccountInfo() {
        cout << "\nAccount Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Balance: RS." << balance << endl;
        cout << "Bank Name: " << bankName << endl;
        cout << "Status: " << (active ? "Active" : "Inactive") << endl;
    }

    double getBalance(){
        return balance;
    }

    string getAccountNumber(){
        return accountNumber;
    }

    // static functions
    static int getTotalAccounts(){
        return totalAccounts;
    }

    static void changeBankName(string newBankName){
        bankName = newBankName;
    }

    // pure virtual function
    virtual void calculateInterest() = 0;

    virtual ~BankAccount(){}
};

// static members initialization
int BankAccount::totalAccounts = 0;
string BankAccount::bankName = "Global Bank of Berenga";


// savings account class
class SavingsAccount : public BankAccount{

    double interestRate;
    double minBalance;

    public:

    SavingsAccount(string accountNumber, string accountHolderName,
                   double balance, double interestRate, double minBalance)
        : BankAccount(accountNumber, accountHolderName, balance){

        this->interestRate = interestRate;
        this->minBalance = minBalance;
    }

    // savings account must maintain minimum balance
    bool canWithdraw(double amount) override{
        return amount > 0 && getBalance() - amount >= minBalance;
    }

    void calculateInterest() override{
        double interest = (getBalance() * interestRate) / 100;

        cout << "Savings Account Interest: RS." << interest << endl;
    }

    void displayAccountInfo() override{
        BankAccount::displayAccountInfo();

        cout << "Interest Rate: " << interestRate << "%" << endl;
        cout << "Minimum Balance: RS." << minBalance << endl;
    }
};


// current account class
class CurrentAccount : public BankAccount{

    double overdraftLimit;

    public:

    CurrentAccount(string accountNumber, string accountHolderName,
                   double balance, double overdraftLimit)
        : BankAccount(accountNumber, accountHolderName, balance){

        this->overdraftLimit = overdraftLimit;
    }

    // current account can withdraw even if balance becomes negative
    bool canWithdraw(double amount) override{
        return amount > 0 && getBalance() - amount >= -overdraftLimit;
    }

    void calculateInterest() override{
        cout << "Current account does not earn interest." << endl;
    }

    void displayAccountInfo() override{
        BankAccount::displayAccountInfo();

        cout << "Overdraft Limit: RS." << overdraftLimit << endl;
    }
};


// money transfer class
class MoneyTransfer{

    public:

    void transfer(BankAccount &b1, BankAccount &b2, double amount){

        if(!b1.isActive() || !b2.isActive()){
            cout << "One or both accounts are inactive." << endl;
            return;
        }

        if(amount <= 0){
            cout << "Invalid transfer amount." << endl;
            return;
        }

        // checking withdrawal condition before transfer
        if(!b1.canWithdraw(amount)){
            cout << "Transfer failed. Withdrawal condition not satisfied." << endl;
            return;
        }

        // money transfer
        if(b1.withdraw(amount)){

            b2.deposit(amount);

            cout << "\nTransfer successful!" << endl;
            cout << "From: " << b1.getAccountNumber() << endl;
            cout << "To: " << b2.getAccountNumber() << endl;
        }
    }
};


// finding account using account number
BankAccount* findAccount(vector<unique_ptr<BankAccount>> &accounts,
                         string accNo){

    for(auto &acc : accounts){
        if(acc->getAccountNumber() == accNo){
            return acc.get();
        }
    }

    return nullptr;
}


int main(){

    // storing all accounts dynamically
    vector<unique_ptr<BankAccount>> accounts;

    MoneyTransfer mt;

    int choice;

    cout << "====================================" << endl;
    cout << "       GLOBAL BANK OF BERENGA       " << endl;
    cout << "====================================" << endl;

    do{

        cout << "\n--------------- MENU ---------------" << endl;
        cout << "1. Create Savings Account" << endl;
        cout << "2. Create Current Account" << endl;
        cout << "3. Deposit Money" << endl;
        cout << "4. Withdraw Money" << endl;
        cout << "5. Transfer Money" << endl;
        cout << "6. Display All Accounts" << endl;
        cout << "7. Calculate Interest" << endl;
        cout << "8. Search Account" << endl;
        cout << "9. Change Bank Name" << endl;
        cout << "10. Total Accounts" << endl;
        cout << "0. Exit" << endl;
        cout << "------------------------------------" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        string accNo, name;
        double balance, amount;

        BankAccount *acc;

        switch(choice){

            case 1:{

                double rate, minBalance;

                cout << "Enter Account Number: ";
                cin >> accNo;

                cout << "Enter Account Holder Name: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, name);

                cout << "Enter Initial Balance: ";
                cin >> balance;

                cout << "Enter Interest Rate: ";
                cin >> rate;

                cout << "Enter Minimum Balance: ";
                cin >> minBalance;

                if(balance < minBalance || minBalance < 0 || rate < 0){
                    cout << "Invalid account details." << endl;
                    break;
                }

                if(findAccount(accounts, accNo)){
                    cout << "Account already exists." << endl;
                    break;
                }

                accounts.push_back(make_unique<SavingsAccount>(
                    accNo, name, balance, rate, minBalance
                ));

                cout << "Savings Account Created Successfully!" << endl;

                break;
            }

            case 2:{

                double limit;

                cout << "Enter Account Number: ";
                cin >> accNo;

                cout << "Enter Account Holder Name: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, name);

                cout << "Enter Initial Balance: ";
                cin >> balance;

                cout << "Enter Overdraft Limit: ";
                cin >> limit;

                if(balance < 0 || limit < 0){
                    cout << "Invalid account details." << endl;
                    break;
                }

                if(findAccount(accounts, accNo)){
                    cout << "Account already exists." << endl;
                    break;
                }

                accounts.push_back(make_unique<CurrentAccount>(
                    accNo, name, balance, limit
                ));

                cout << "Current Account Created Successfully!" << endl;

                break;
            }

            case 3:{

                cout << "Enter Account Number: ";
                cin >> accNo;

                acc = findAccount(accounts, accNo);

                if(acc){
                    cout << "Enter Amount: ";
                    cin >> amount;

                    acc->deposit(amount);
                }
                else{
                    cout << "Account not found." << endl;
                }

                break;
            }

            case 4:{

                cout << "Enter Account Number: ";
                cin >> accNo;

                acc = findAccount(accounts, accNo);

                if(acc){
                    cout << "Enter Amount: ";
                    cin >> amount;

                    acc->withdraw(amount);
                }
                else{
                    cout << "Account not found." << endl;
                }

                break;
            }

            case 5:{

                string from, to;

                cout << "Enter Sender Account Number: ";
                cin >> from;

                cout << "Enter Receiver Account Number: ";
                cin >> to;

                BankAccount *sender = findAccount(accounts, from);
                BankAccount *receiver = findAccount(accounts, to);

                if(sender && receiver && sender != receiver){

                    cout << "Enter Transfer Amount: ";
                    cin >> amount;

                    mt.transfer(*sender, *receiver, amount);
                }
                else{
                    cout << "Invalid account details." << endl;
                }

                break;
            }

            case 6:{

                if(accounts.empty()){
                    cout << "No accounts available." << endl;
                    break;
                }

                for(auto &acc : accounts){
                    acc->displayAccountInfo();
                    cout << "--------------------------------" << endl;
                }

                break;
            }

            case 7:{

                cout << "Enter Account Number: ";
                cin >> accNo;

                acc = findAccount(accounts, accNo);

                if(acc){
                    acc->calculateInterest();
                }
                else{
                    cout << "Account not found." << endl;
                }

                break;
            }

            case 8:{

                cout << "Enter Account Number: ";
                cin >> accNo;

                acc = findAccount(accounts, accNo);

                if(acc){
                    acc->displayAccountInfo();
                }
                else{
                    cout << "Account not found." << endl;
                }

                break;
            }

            case 9:{

                string newName;

                cout << "Enter New Bank Name: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, newName);

                BankAccount::changeBankName(newName);

                cout << "Bank Name Updated Successfully!" << endl;

                break;
            }

            case 10:{

                cout << "Total Accounts: "
                     << BankAccount::getTotalAccounts() << endl;

                break;
            }

            case 0:

                cout << "Thank you for using our banking system!" << endl;
                break;

            default:

                cout << "Invalid choice. Try again." << endl;
        }

    }while(choice != 0);

    return 0;
}
