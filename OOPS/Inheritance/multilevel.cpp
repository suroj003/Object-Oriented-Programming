#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Person {
protected:
    string name;
    int age;
    string gender;
    string address;
    string contact;

public:
    Person(string name, int age, string gender, string address, string contact) {
        this->name = name;
        this->age = age;
        this->gender = gender;
        this->address = address;
        this->contact = contact;
    }

    void displayPersonalInfo() {
        cout << "Name : " << name << endl;
        cout << "Age : " << age << endl;
        cout << "Gender : " << gender << endl;
        cout << "Address : " << address << endl;
    }

    void updateContact(string newNo) {
        contact = newNo;
        cout << "Contact number updated successfully.\n";
    }

    void celebrateBirthday() {
        age++;
        cout << "Happy Birthday " << name << "!" << endl;
    }
};

class Student : public Person {
protected:
    string roll_no;
    string dept;
    int year_of_study;
    float cgpa;
    vector<string> subjects;

public:
    Student(string name, int age, string gender, string address,
            string contact, string roll_no, string dept,
            int year_of_study, float cgpa,
            vector<string> subjects)
        : Person(name, age, gender, address, contact) {

        this->roll_no = roll_no;
        this->dept = dept;
        this->year_of_study = year_of_study;
        this->cgpa = cgpa;
        this->subjects = subjects;
    }

    void enrollInCourse(string sub) {
        subjects.push_back(sub);
    }

    void calculateCGPA(vector<float> grades) {
        float sum = 0;

        for (float grade : grades)
            sum += grade;

        if (!grades.empty())
            cgpa = sum / grades.size();
    }

    void displayStudentInfo() {
        displayPersonalInfo();
        cout << "Roll Number : " << roll_no << endl;
        cout << "Department : " << dept << endl;
        cout << "Year of Study : " << year_of_study << endl;
        cout << "CGPA : " << cgpa << endl;

        cout << "Enrolled Courses : ";
        for (string course : subjects)
            cout << course << " ";
        cout << endl;
    }
};

class GraduateStudent : public Student {
private:
    string thesisTopic;
    string supervisorName;
    float researchFundingAmount;
    int publicationsCount;
    bool thesisSubmitted;

public:
    GraduateStudent(string name, int age, string gender,
                    string address, string contact,
                    string roll_no, string dept,
                    int year_of_study, float cgpa,
                    vector<string> subjects,
                    string thesisTopic,
                    string supervisorName,
                    float researchFundingAmount,
                    int publicationsCount)
        : Student(name, age, gender, address, contact,
                  roll_no, dept, year_of_study,
                  cgpa, subjects) {

        this->thesisTopic = thesisTopic;
        this->supervisorName = supervisorName;
        this->researchFundingAmount = researchFundingAmount;
        this->publicationsCount = publicationsCount;
        thesisSubmitted = false;
    }

    void submitThesis() {
        thesisSubmitted = true;
        cout << "Thesis on \"" << thesisTopic
             << "\" has been submitted successfully." << endl;
    }

    void addPublication() {
        publicationsCount++;
        cout << "Publication added successfully." << endl;
    }

    void displayGraduateInfo() {
        displayStudentInfo();
        cout << "Thesis Topic : " << thesisTopic << endl;
        cout << "Supervisor Name : " << supervisorName << endl;
        cout << "Research Funding Amount : " << researchFundingAmount << endl;
        cout << "Publications Count : " << publicationsCount << endl;
    }
};

int main() {

    vector<string> courses = {
        "DBMS",
        "Python",
        "Microprocessors",
        "Data Structures and Algorithms",
        "Object Oriented Programming"
    };

    GraduateStudent gradStudent(
        "Suroj",
        21,
        "Male",
        "Silchar",
        "7575955933",
        "25CS10125",
        "Computer Science & Engineering",
        2,
        7.71,
        courses,
        "AI in Healthcare",
        "Dr. Smith",
        50000.0,
        3
    );

    gradStudent.displayGraduateInfo();

    cout << endl;

    gradStudent.enrollInCourse("Machine Learning");

    vector<float> grades = {8.2, 7.9, 8.5, 9.0};

    gradStudent.calculateCGPA(grades);
    gradStudent.addPublication();
    gradStudent.submitThesis();
    gradStudent.celebrateBirthday();
    gradStudent.updateContact("9876543210");

    cout << "\nUpdated Details:\n";
    gradStudent.displayGraduateInfo();

    return 0;
}