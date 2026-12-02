#include<iostream>
using namespace std;

int main(){
    try{
        int *arr=new int[10000];
        throw "Memory allocation failed!";
        delete[] arr;
    }
    catch (const char* msg){
        cout<<msg<<endl;
    }
   
}