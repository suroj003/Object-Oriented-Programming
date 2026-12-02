/*(Adding Large Integers) In C++, the largest int value is 2147483647 (check if it is true?). So, an integer larger than this cannot be stored and processed as an integer. Similarly, if the sum or product of two positive integers is greater than 2147483647, the result will be incorrect. One way to store and manipulate large integers is to store each individual digit of the number in an array. Write a program that inputs two positive integers of, at most, 20 digits and outputs the sum of the numbers. If the sum of the numbers has more than 20 digits, output the sum with an appropriate message. Your program must, at least, contain a function to read and store a number into an array and another function to output the sum of the numbers. (Hint: Read numbers as strings and store the digits of the number in the reverse order.) After that, in the same program; Design a class named “largeIntegers” such that an object of this class can store an integer of any number of digits. Add operations to add, subtract, multiply, and compare integers stored in two objects. Also add constructors to properly initialize objects and functions to set, retrieve, and print the values of objects. Note: use of the dynamic memory allocation operators new and delete must be in your program*/


#include<iostream>
#include<vector>
#include<climits>
#include<string>
using namespace std;
const int MAX_DIGITS = 20;
void isGreatestNum(){
    if(INT_MAX==2147483647){
        cout << "The largest int value is 2147483647." << endl;
    }
    else{
        cout << "The largest int value is not 2147483647." << endl;
    }
}
void showOverflow(int a,int b){
    a=INT_MAX;
    b=a+1;
    cout<<"The value of b is 2147483648 which is greater than the maximum value of int i.e. 2147483647. Hence, the result will be incorrect."<<endl;
}
int readNumber(int arr[], int size) {
    string num;
    cout << "Enter a number: ";
    cin >> num;

    int len = num.length();

    for (int i = 0; i < len; i++) {
        arr[i] = num[len - 1 - i] - '0';
    }

    return len;
}


int main(){
    isGreatestNum();
    showOverflow(0, 0);
    return 0;
}