#include <iostream>
#include <string>

using namespace std;

// লেভেল ১: Base Class
class Vehicle {
protected:
    string brand;
    int year;

public:
    Vehicle(string b, int y) : brand(b), year(y) {}

    void displayBasicInfo() {
        cout << "Brand: " << brand << " | Year: " << year << endl;
    }
};

// লেভেল ২: Car (Vehicle কে ইনহেরিট করছে)
class Car : public Vehicle {
protected:
    int numDoors;

public:
    Car(string b, int y, int doors) : Vehicle(b, y), numDoors(doors) {}

    void openTrunk() {
        cout << brand << "'s trunk is now open." << endl;
    }
};

// লেভেল ২: Truck (Vehicle কে ইনহেরিট করছে)
class Truck : public Vehicle {
private:
    double payloadCapacity; // টন হিসেবে

public:
    Truck(string b, int y, double payload) : Vehicle(b, y), payloadCapacity(payload) {}

    void loadCargo() {
        cout << brand << " is loading cargo. Capacity: " << payloadCapacity << " tons." << endl;
    }
};

// লেভেল ৩: ElectricCar (Car কে ইনহেরিট করছে)
class ElectricCar : public Car {
private:
    int batteryCapacity; // kWh হিসেবে

public:
    ElectricCar(string b, int y, int doors, int battery) 
        : Car(b, y, doors), batteryCapacity(battery) {}

    void chargeBattery() {
        cout << brand << " is charging. Battery Capacity: " << batteryCapacity << " kWh." << endl;
    }
};

int main() {
    cout << "--- Vehicle Hierarchy Simulation ---" << endl;

    // ইলেকট্রিক কার
    cout << "\nInitializing Electric Car..." << endl;
    ElectricCar myTesla("Tesla Model S", 2023, 4, 100);
    myTesla.displayBasicInfo(); // Vehicle থেকে
    myTesla.openTrunk();        // Car থেকে
    myTesla.chargeBattery();    // ElectricCar এর নিজস্ব

    // ট্রাক
    cout << "\nInitializing Heavy Truck..." << endl;
    Truck myVolvo("Volvo FH16", 2021, 25.5);
    myVolvo.displayBasicInfo(); // Vehicle থেকে
    myVolvo.loadCargo();        // Truck এর নিজস্ব

    return 0;
}
































/**
 * Topic: Vehicle Hierarchy (Domain Modeling)
 * File: 14_Vehicle_Hierarchy.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা আরেকটি চমৎকার রিয়েল-লাইফ ডোমেন মডেল 'Vehicle Hierarchy' ডিজাইন করব।
 * 
 * জেনারেশন লেভেল:
 *              [ Vehicle ] (Base)
 *             /           \
 *          [ Car ]       [ Truck ] (Hierarchical)
 *             |
 *       [ ElectricCar ] (Specialization)
 */
