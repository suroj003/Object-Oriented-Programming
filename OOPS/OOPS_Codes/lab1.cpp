/*Define the class student with the components as {first_name, last_name, courseScore, CGPA, scholarID, and courseGrade. Add member functions to manipulate the data members (Note that the data members of the class student must be private). Write a program to illustrate the class student.  Read inputs from the user.  Display the data entered.  Eligibility to sit in the placement drive: a student must be having cgpa 7.5 and above, and the courseGrade must be “C” or above.  (90 and above = “A”, 80 – 89 = “B”, 70 – 79 = “C”, 60 – 69= “D”, 50 – 59= “E”, and less than 50 is “F”). The courseGrade is calculated from courseScore using related grading scheme by considering all the students who have registered in that subject.  Display the students details who have eligible for the campus placement and who are not. */

#include<iostream>
#include<string>
#include<vector>
using namespace std;

class Student{
    //Data members of the class in  private access specifier
    string first_name;
    string last_name;
    int courseScore;
    double cgpa;
    string scholarID;
    string courseGrade;
    public:
    //Constructor to initialize the data members of the class
    Student(string first_name,string last_name,int courseScore,double cgpa,string scholarID){
        this->first_name=first_name;
        this->last_name=last_name;
        this->courseScore=courseScore;
        this->cgpa=cgpa;
        this->scholarID=scholarID;
        this->courseGrade=grade();
    }
    //Function to print the details of the student
    void display(){
        cout<<"Student Details : "<<endl;
        cout<<"First Name : "<<first_name<<endl;
        cout<<"Last Name : "<<last_name<<endl;
        cout<<"Course Score : "<<courseScore<<endl;
        cout<<"CGPA : "<<cgpa<<endl;
        cout<<"Scholar ID : "<<scholarID<<endl;
        cout<<"Course Grade : "<<courseGrade<<endl;
    }
    //Function to calculate the course grade based on the course score
    string grade(){
        if(courseScore>=90){
            return "A";
        }
        else if(courseScore>=80 && courseScore<90){
            return "B";
        }
        else if(courseScore>=70 && courseScore<80){
            return "C";
        }
        else if(courseScore>=60 && courseScore<70){
            return "D";
        }
        else if(courseScore>=50 && courseScore<60){
            return "E";
        }
        else{
            return "F";
        }
    }
    //Function to check the eligibility of the student for the campus placement
    bool isEligible(){
        if(cgpa>=7.5 && (courseGrade=="A" || courseGrade=="B" || courseGrade=="C")){
            return true;
        }
        else{
            return false;
        }
    }
};
int main() {

    vector<Student> students = {
        Student("Suroj", "Nath", 85, 7.71, "25CS10125"),
        Student("Debarka", "Das", 100, 9.26, "25CS10127"),
        Student("Abhijit", "Mandal", 80, 8.5, "25CS10128"),
    };

    cout << "\n===== ALL STUDENTS =====\n";

    for(Student &s : students) {
        s.display();
    }

    cout << "\n===== ELIGIBLE STUDENTS =====\n";

    for(Student &s : students) {
        if(s.isEligible()) {
            s.display();
        }
    }

    cout << "\n===== NOT ELIGIBLE STUDENTS =====\n";

    for(Student &s : students) {
        if(!s.isEligible()) {
            s.display();
        }
    }

    return 0;
}