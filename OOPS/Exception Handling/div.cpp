#include<iostream>
using namespace std;

int main(){
    int a,b;
    cout<<"Enter two numbers: ";
    cin>>a>>b;

    try{
        if(b==0){
            throw "Division by zero error!";
        }
    }
    catch (const char* msg){
        cout<<msg<<endl;
    }
}