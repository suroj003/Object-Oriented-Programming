#include <iostream>
#include<string>
#include<bits/stdc++.h>
using namespace std;

class Customer{
    string name;
    int acc_no;
    int balance;
    bool isActive;
    public:
    //Constructor
    Customer(string name,int acc_no,int balance,bool isActive){
        this->name=name;
        this->acc_no=acc_no;
        this->balance=balance;
        this->isActive=isActive;
    }
    //Deposit amount
    void deposit(int amt){
        if(isActive){
            balance+=amt;
            cout<<"Rs."<<amt<<" is successfully credited to your account"<<endl;
        }
        else{
            cout<<"Your account is not active"<<endl;
        }
    }
    //Debit amount
    void withdraw(int amt){
        if(isActive){
            if(balance>=amt){
                balance-=amt;
                cout<<"Rs."<<amt<<" is successfully debited from your account"<<endl;
            }
            else{
                cout<<"Insufficient balance"<<endl;
            }
        }
        else{
            cout<<"Your account is not active"<<endl;
        }
    }
    //Show Account details
    void displayDetails(){
        cout<<"Name: "<<name<<endl;
        cout<<"Account Number: "<<acc_no<<endl;
        cout<<"Balance: "<<balance<<endl;
        cout<<"Account Status: "<<(isActive?"Active":"Inactive")<<endl;
    }
    //Transfer money
    void transfer(int amt,Customer &receiver){
        if(isActive && receiver.isActive){
            if(balance>=amt){
                balance-=amt;
                receiver.balance+=amt;
                cout<<"Rs."<<amt<<" is successfully transferred to "<<receiver.name<<endl;
            }
            else{
                cout<<"Insufficient balance"<<endl;
            }
        }
        else{
            cout<<"Either your account or receiver's account is not active"<<endl;
        }
    }
    //Deactivate account
    void deactivateAccount(){
        isActive=false;
        cout<<"Your account has been deactivated"<<endl;
    }
    //Interest calculate
    double calculateInterest(int years,double rate){
        return balance*rate*years/100;
    }
    //Apply interest
    void applyInterest(int years,double rate){
        balance+=calculateInterest(years,rate);
        cout<<"Interest has been applied to your account"<<endl;
    }
    //Show live account balance
    void checkBalance(){
        cout<<"Account balance is : "<<balance<<"Rs.\n";
    }
    //Destructor
    ~Customer(){
        cout<<"Account for : "<<name<<" is now closed\n";
    }
};

int main(){
    Customer c1("Suroj", 12345, 100000, true);
    Customer c2("Rohit", 67890, 50000, true);

    c1.displayDetails();
    cout<<endl;
    c2.displayDetails();
    cout<<endl;

    c1.deposit(5000);
    c1.withdraw(2000);
    c1.transfer(3000, c2);

    cout<<endl;
    c1.displayDetails();
    cout<<endl;
    c2.displayDetails();

    cout<<"Interest earned by c1: Rs."<<c1.calculateInterest(1, 5)<<endl;
    cout<<"Interest earned by c2: Rs."<<c2.calculateInterest(1, 5)<<endl;
    c1.applyInterest(1, 5);
    c2.applyInterest(1, 5); 
    c1.displayDetails();
    c2.displayDetails();
    return 0;
}