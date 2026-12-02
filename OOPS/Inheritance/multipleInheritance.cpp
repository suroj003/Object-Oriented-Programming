/*Multiple Inheritance
Scenario: A tech company is designing software for a hybrid device — a SmartWatch — that must behave like both a communication device and a fitness device, combining functionality from two independent parent classes.
Class 1: Phone
Attributes:
phoneNumber (String)
networkSignalStrength (int, 0–5 bars)
callDuration (int, in seconds)
isInCall (boolean)
Methods:
makeCall(String number) — sets isInCall = true, prints call initiation
endCall() — sets isInCall = false, resets callDuration
sendMessage(String number, String text) — prints message sent
checkSignal() — returns networkSignalStrength
Class 2: FitnessTracker
Attributes:
stepCount (int)
heartRate (int, bpm)
caloriesBurned (float)
sleepHoursTracked (float)
Methods:
trackSteps(int steps) — increments stepCount
monitorHeartRate() — updates and returns current heartRate
calculateCaloriesBurned() — computes calories based on steps and heart rate
generateHealthReport() — prints steps, calories, heart rate, sleep
Derived Class: SmartWatch (inherits from both Phone and FitnessTracker)
Additional Attributes:
batteryPercentage (float)
screenBrightness (int)
Additional Methods:
displayDashboard() — shows both call status and health stats together
powerSaveMode() — reduces brightness and pauses non-critical tracking*/
#include<iostream>
#include<string>
using namespace std;

class Phone {
    string phoneNumber;
    int networkSignalStrength; // 0 to 5 bars
    int callDuration; // in seconds
    protected:
    bool isInCall;
public:

    Phone(string number,int networkSignalStrength,int callDuration,bool isInCall)
    {
        this->phoneNumber=number;
        this->networkSignalStrength=networkSignalStrength;
        this->callDuration=callDuration;
        this->isInCall=isInCall;
    }

    void makeCall(string number){
        if(!isInCall){
            isInCall=true;
            cout<<"Calling "<<number<<"..."<<endl;
        }
        else{
            cout<<"Already in a call."<<endl;
        }
    }
    void endCall(){
        if(isInCall){
            isInCall=false;
            callDuration=0;
            cout<<"Call ended."<<endl;
        }
        else{
            cout<<"No ongoing call to end."<<endl;
        }
    }

    void sendMessage(string number,string text){
        cout<<"Message sent to "<<number<<": "<<text<<endl;
    }

    int checkSignal(){
        return networkSignalStrength;
    }

};

class FitnessTracker {
    int stepCount;
    int heartRate; // in bpm
    float caloriesBurned;
    float sleepHoursTracked;

    public:
    FitnessTracker(int stepCount,int heartRate,float caloriesBurned,float sleepHoursTracked)
    {
        this->stepCount=stepCount;
        this->heartRate=heartRate;
        this->caloriesBurned=caloriesBurned;
        this->sleepHoursTracked=sleepHoursTracked;
    }
    void trackSteps(int steps){
        stepCount+=steps;
        cout<<"Tracked "<<steps<<" steps. Total steps: "<<stepCount<<endl;
    }
    void monitorHeartRate(){
        // Simulating heart rate monitoring
        heartRate=70+rand()%30; // Random heart rate between 70 and 100 bpm
        cout<<"Current heart rate: "<<heartRate<<" bpm"<<endl;
    }
    void calculateCaloriesBurned(){
        // Simple formula for calories burned based on steps and heart rate
        caloriesBurned=(stepCount*0.04)+(heartRate*0.1);
        cout<<"Calories burned: "<<caloriesBurned<<endl;
    }
    void generateHealthReport(){
        cout<<"Health Report:"<<endl;
        cout<<"Steps: "<<stepCount<<endl;
        cout<<"Calories Burned: "<<caloriesBurned<<endl;
        cout<<"Heart Rate: "<<heartRate<<" bpm"<<endl;
        cout<<"Sleep Hours Tracked: "<<sleepHoursTracked<<endl;
    }
};

class smartWatch: public Phone, public FitnessTracker{
    int screenBrightness;
    float batteryPercentage;
    public:
    smartWatch(string number,int networkSignalStrength,int callDuration,bool isInCall,
                int stepCount,int heartRate,float caloriesBurned,float sleepHoursTracked,
                int screenBrightness,float batteryPercentage)
                : Phone(number,networkSignalStrength,callDuration,isInCall),
                  FitnessTracker(stepCount,heartRate,caloriesBurned,sleepHoursTracked)
    {
        this->screenBrightness=screenBrightness;
        this->batteryPercentage=batteryPercentage;
    }
    void displayDashboard(){
        cout<<"SmartWatch Dashboard:"<<endl;
        cout<<"Battery: "<<batteryPercentage<<"%"<<endl;
        cout<<"Screen Brightness: "<<screenBrightness<<endl;
        cout<<"Call Status: "<<(isInCall?"In Call":"Not in Call")<<endl;
        cout<<"Signal Strength: "<<checkSignal()<<" bars"<<endl;
        generateHealthReport();
    }
    void powerSaveMode(){
        screenBrightness=10; // Reduce brightness
        cout<<"Power Save Mode Activated. Screen brightness reduced to "<<screenBrightness<<endl;
    }
};

int main(){
    smartWatch myWatch("123-456-7890",4,0,false,1000,75,50.0,7.5,80,90.0);
    myWatch.displayDashboard();
    myWatch.makeCall("987-654-3210");
    myWatch.trackSteps(500);
    myWatch.monitorHeartRate();
    myWatch.calculateCaloriesBurned();
    myWatch.generateHealthReport();
    myWatch.powerSaveMode();
    myWatch.endCall();
    return 0;
}
