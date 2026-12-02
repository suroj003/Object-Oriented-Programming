#include<iostream>
using namespace std;

class laptop{
    string brand;
    double screen_size,battery_level,battery_life;
    string processor;
    int ram,storage;
    bool isOn;
    public:
    laptop(string brand,double screen_size,string processor,int ram,int storage,double battery_level,double battery_life,bool isOn){
        this->brand=brand;
        this->screen_size=screen_size;
        this->processor=processor;
        this->ram=ram;
        this->storage=storage;
        this->battery_level=battery_level;
        this->battery_life=battery_life;
        this->isOn=isOn;
    }
    void powerOn(){
        if(!isOn){
            isOn=true;
            cout<<"Laptop is powered on"<<endl;
        }
        else{
            cout<<"Laptop is already on"<<endl;
        }
    }
    void powerOff(){
        if(isOn){
            isOn=false;
            cout<<"Laptop is powered off"<<endl;
        }
        else{
            cout<<"Laptop is already off"<<endl;
        }
    }
    void openApp(string app,double amt){
        if(isOn){
            cout<<app<<" is opened"<<endl;
            battery_level-=amt;
            battery_life-=amt;
        }
        else{
            cout<<"Laptop is off. Please power on the laptop first"<<endl;
        }
        cout<<"Battery Level: "<<battery_level<<"%"<<endl;
        cout<<"Battery Life: "<<battery_life<<" hours"<<endl;
    }
    void CloseApp(string app,double amt){
        if(isOn){
            cout<<app<<" is closed"<<endl;
            battery_life+=amt;
            battery_level-=amt;
        }
        else{
            cout<<"Laptop is off. Please power on the laptop first"<<endl;
        }
        cout<<"Battery Level: "<<battery_level<<"%"<<endl;
        cout<<"Battery Life: "<<battery_life<<" hours"<<endl;
    }
    void chargeBattery(double amount){
        battery_level+=amount;
        if(battery_level>100){
            battery_level=100;
            cout<<"Battery is fully charged, Please unplug the charger"<<endl;
        }
        cout<<"Battery Level: "<<battery_level<<"%"<<endl;
        cout<<"Battery Life: "<<battery_life<<" hours"<<endl;
    }
    void displaySpecs(){
        cout<<"Brand: "<<brand<<endl;
        cout<<"Screen Size: "<<screen_size<<" inches"<<endl;
        cout<<"Processor: "<<processor<<endl;
        cout<<"RAM: "<<ram<<" GB"<<endl;
        cout<<"Storage: "<<storage<<" GB"<<endl;
        cout<<"Battery Level: "<<battery_level<<"%"<<endl;
        cout<<"Laptop Status: "<<(isOn?"On":"Off")<<endl;
        cout<<"Battery Life: "<<battery_life<<" hours"<<endl;
    }
};


int main(){
    laptop L1("HP NoteBook 15",15.8,"Intel Core i5",16,512,69,15,true);
    L1.displaySpecs();

}