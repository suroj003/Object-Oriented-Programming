#include<iostream>
#include<string>
using namespace std;

class Car{
    string model;
    int year;
    double fuelLevel;
    int speed;
    int topSpeed;
    bool isRunning;
    public:
    Car(string model,int year,double fuelLevel,int speed,int topSpeed,bool isRunning){
        this->model=model;
        this->year=year;
        this->fuelLevel=fuelLevel;
        this->speed=speed;
        this->topSpeed=topSpeed;
        this->isRunning=isRunning;
    }

    void startEngine(){
        if(!isRunning){
            isRunning=true;
            cout<<"Engine started\n";
        }
        else{
            cout<<"Engine is already running\n";
        }
    }
    void stopEngine(){
        if(!isRunning){
            cout<<"Engine is already off\n";
        }
        else{
            isRunning=false;
            cout<<"Running is stopped\n";
        }
    }
    void accerate(int amount){
        speed+=amount;
        if(speed>topSpeed){
            speed=topSpeed;
        }
        cout<<"Car is accerated successfully\n";
    }
    void brake(int amount){
        speed-=amount;
        if(speed<0){
            speed=0;
            cout<<"Car is stopped\n";
        }
        cout<<"Deaccelerated successfully\n";
    }
    void refuel(int amount){
        fuelLevel+=amount;
        if(fuelLevel>50){
            fuelLevel=50;
            cout<<"Tank full\n";
        }
        cout<<"Refueling done\n";
    }
    void printStatus(){
        cout<<"Model : "<<model<<endl;
        cout<<"Current speed : "<<speed<<"Km/h"<<endl;
        cout<<"Top speed : "<<topSpeed<<"Km/h"<<endl;
        cout<<"Fuel Level "<<fuelLevel<<"L"<<endl;
        cout<<"Is Running : "<<((isRunning==true)?"Yes":"No")<<endl;
    }
};

int main(){
    Car c1("BMW",2025,40,78,400,true);
    c1.printStatus();
    c1.refuel(50);
    c1.accerate(400);
    c1.printStatus();
}