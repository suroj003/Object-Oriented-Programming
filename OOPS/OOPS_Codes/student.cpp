/*Student Class
Attributes: name (string), rollNo (int), marks[5] (array of ints).
Methods: constructor to initialize all fields, calculateTotal(), calculateAverage(), displayDetails() (prints name, roll, total, average, and grade based on average: A≥90, B≥75, C≥50, else D).*/

#include<iostream>
#include<string>
using namespace std;

class student{
    string name;
    int roll_no;
    int mark[5];
    int Class;
    public:
    student(string name,int roll_no,int mark[],int Class){
        this->name=name;
        this->roll_no=roll_no;
        for(int i=0;i<5;i++){
            this->mark[i]=mark[i];
        }
        this->Class=Class;
    }
    int calculateTotal(){
        int sum=0;
        for(int i=0;i<5;i++){
            sum+=mark[i];
        }
        return sum;
    }
    double average(){
        int avrg=0;
        return (double)calculateTotal()/5;
    }
    bool isPassed(int mark[]){
        return average()>40;
    }
    int grade(){
        double total=average();
        if(total>=90){  
            return 'A';
        }
        else if(total>=75){
            return 'B';
        }
        else if(total>=50){
            return 'C';
        }
        else if(total<50 && total>=40){
            return 'D';
        }
        else{
            return 'F';
        }
    }
    void displayDetails(){
        cout<<"Name: "<<name<<endl;
        cout<<"Class : "<<Class<<endl;
        cout<<"Marks : ";
        for(int i=0;i<5;i++){
            cout<<mark[i]<<" ";
        }
        cout<<endl;
        cout<<"Total : "<<calculateTotal()<<endl;
        cout<<"Average : "<<average()<<endl;
        cout<<"IsPassed : "<<(isPassed(mark)?"Yes":"No")<<endl;
        cout<<"Grade : "<<(char)grade()<<endl;
    }
};

int main(){
    int mark[5] = {99, 80, 86, 90, 84};
    student s1("Suroj",1,mark,10);
    s1.displayDetails();
    int mark2[5] = {20, 9, 30, 23, 40};
    student s2("Shibam", 2, mark2, 10);
    s2.displayDetails();
    int mark3[]={10,20,33,4,0};
    student s3("Sourav", 3, mark3, 10);
    s3.displayDetails();
}