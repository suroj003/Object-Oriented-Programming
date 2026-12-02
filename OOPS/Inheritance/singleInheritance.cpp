/*Single Inheritance
Scenario: A vehicle rental company wants to build a system to manage its fleet, starting with a general Vehicle class and a more specific Car class that inherits from it.
Base Class: Vehicle
Attributes:
registrationNumber (String)
brand (String)
model (String)
manufactureYear (int)
fuelLevel (float, percentage)
currentSpeed (float)
isRented (boolean)
isRunning(boolean)
Methods:
startEngine() — sets engine status to on
stopEngine() — sets engine status to off
accelerate(float amount) — increases currentSpeed
brake(float amount) — decreases currentSpeed
refuel(float amount) — increases fuelLevel, capped at 100
displayVehicleInfo() — prints registration, brand, model, year
Derived Class: Car (inherits from Vehicle)
Additional Attributes:
numberOfDoors (int)
transmissionType (String — "Manual"/"Automatic")
seatingCapacity (int)
hasSunroof (boolean)
Additional Methods:
openSunroof() — only works if hasSunroof is true
switchTransmissionMode() — toggles between manual/automatic display info
displayCarInfo() — calls parent's displayVehicleInfo() and additionally prints doors, transmission, and seating capacity
Task: Write the Vehicle and Car classes as described. Create a Car object, rent it out (isRented = true), accelerate it, refuel it when low, and print full details using displayCarInfo(). Demonstrate that Car can access and use all inherited methods and attributes from Vehicle without redefining them.*/

#include <iostream>
#include <string>
using namespace std;

class Vehicle {
    string brand, model, reg_no;
    int year;
    bool isRented;
    float fuelLevel, currentSpeed;
    bool isRunning;

public:
    Vehicle(string brand, string model, string reg_no,
            int year, bool isRented,
            float fuelLevel, float currentSpeed,
            bool isRunning) {
        this->brand = brand;
        this->model = model;
        this->reg_no = reg_no;
        this->year = year;
        this->isRented = isRented;
        this->fuelLevel = fuelLevel;
        this->currentSpeed = currentSpeed;
        this->isRunning = isRunning;
    }

    void startEngine() {
        if (!isRunning) {
            isRunning = true;
            cout << "Engine started." << endl;
        } else {
            cout << "Engine is already running." << endl;
        }
    }

    void stopEngine() {
        if (isRunning) {
            isRunning = false;
            cout << "Engine stopped." << endl;
        } else {
            cout << "Engine is already off." << endl;
        }
    }

    void accelerate(float amount) {
        if (isRunning) {
            currentSpeed += amount;
            cout << "Accelerated by " << amount
                 << " km/h. Current speed: "
                 << currentSpeed << " km/h." << endl;
        } else {
            cout << "Cannot accelerate. Engine is off." << endl;
        }
    }

    void brake(float amount) {
        if (isRunning) {
            currentSpeed -= amount;
            if (currentSpeed < 0)
                currentSpeed = 0;

            cout << "Braked by " << amount
                 << " km/h. Current speed: "
                 << currentSpeed << " km/h." << endl;
        } else {
            cout << "Cannot brake. Engine is off." << endl;
        }
    }

    void refuel(float amount) {
        fuelLevel += amount;
        if (fuelLevel > 100)
            fuelLevel = 100;

        cout << "Refueled by " << amount
             << "%. Current fuel level: "
             << fuelLevel << "%." << endl;
    }

    void displayVehicleInfo() {
        cout << "Registration Number: " << reg_no << endl;
        cout << "Brand: " << brand << endl;
        cout << "Model: " << model << endl;
        cout << "Manufacture Year: " << year << endl;
    }
};

class Car : public Vehicle {
    int numberOfDoors;
    string transmissionType;
    int seatingCapacity;
    bool hasSunroof;

public:
    Car(string brand, string model, string reg_no,
        int year, bool isRented,
        float fuelLevel, float currentSpeed,
        bool isRunning,
        int doors, string transmission,
        int capacity, bool sunroof)
        : Vehicle(brand, model, reg_no, year, isRented,
                  fuelLevel, currentSpeed, isRunning) {

        numberOfDoors = doors;
        transmissionType = transmission;
        seatingCapacity = capacity;
        hasSunroof = sunroof;
    }

    void openSunroof() {
        if (hasSunroof)
            cout << "Sunroof opened." << endl;
        else
            cout << "This car does not have a sunroof." << endl;
    }

    void switchTransmissionMode() {
        if (transmissionType == "Manual")
            transmissionType = "Automatic";
        else
            transmissionType = "Manual";

        cout << "Transmission mode switched to "
             << transmissionType << "." << endl;
    }

    void displayCarInfo() {
        displayVehicleInfo();
        cout << "Number of Doors: " << numberOfDoors << endl;
        cout << "Transmission Type: " << transmissionType << endl;
        cout << "Seating Capacity: " << seatingCapacity << endl;
        cout << "Sunroof: " << (hasSunroof ? "Yes" : "No") << endl;
    }
};

int main() {
    Car myCar("Toyota", "Camry", "ABC123",
              2020, false, 50.0, 0.0, false,
              4, "Automatic", 5, true);

    myCar.startEngine();
    myCar.accelerate(30);
    myCar.brake(10);
    myCar.refuel(30);
    myCar.openSunroof();
    myCar.switchTransmissionMode();
    myCar.displayCarInfo();
    return 0;
}