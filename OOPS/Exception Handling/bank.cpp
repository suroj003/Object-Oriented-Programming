#include<iostream>
using namespace std;

class Bank{
    string acc_no;
    double balance;
    bool is_active;
    public:
    Bank(string acc_no, double balance, bool is_active){
        this->acc_no=acc_no;
        this->balance=balance;
        this->is_active=is_active;
    }
    

    void deposit(double amount){
        try{
            if(!is_active){
                throw "Account is inactive!";
            }
            balance += amount;
        }
        catch(const char* msg){
            cout<<msg<<endl;
        }
    }


    void withdraw(double amount){
        try{
            if(!is_active){
                throw "Account is inactive!";
            }
            if(amount > balance){
                throw "Insufficient balance!";
            }
            balance -= amount;
        }
        catch(const char* msg){
            cout<<msg<<endl;
        }
    }
};

int main(){
    Bank b1("12345413241413",100000,true);
    b1.deposit(5000);
    b1.withdraw(200000);
    return 0;
}