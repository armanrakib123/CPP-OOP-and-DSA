#include <iostream>
#include <string>

using namespace std;

class Car {
public:
    string brand;
    string model;
    int speed = 0;                       // প্রাথমিক গতি ০ কিমি/ঘণ্টা
    int fuel = 100;                      // প্রাথমিক ফুয়েল ১০০%
    const int maxSpeed = 220;            // সর্বোচ্চ গতিসীমা ২২০ কিমি/ঘণ্টা

    void accelerate() {
        if (fuel <= 0) {
            cout << "Out of fuel! Cannot accelerate." << endl;
            speed = 0;
            return;
        }

        if (speed + 20 <= maxSpeed) {
            speed += 20;
            fuel -= 5;    
            cout << "Accelerated. Current Speed: " << speed << " km/h, Fuel: " << fuel << "%" << endl;
        } else {
            speed = maxSpeed;
            cout << "Already at Max Speed (" << maxSpeed << " km/h)!" << endl;
        }
    }

    void brake() {
        if (speed - 20 >= 0) {
            speed -= 20;
            cout << "Braked. Current Speed: " << speed << " km/h" << endl;
        } else {
            speed = 0;
            cout << "Car is already stopped." << endl;
        }
    }

    void refuel(int amount) {
        if (amount <= 0) {
            cout << "Invalid fuel amount!" << endl;
        } else if (fuel + amount > 100) {
            fuel = 100;
            cout << "Fuel tank is now full (100%)." << endl;
        } else {
            fuel += amount;
            cout << "Added " << amount << "% fuel. Current Fuel: " << fuel << "%" << endl;
        }
    }

    void displayDashboard() {
        cout << "-------- CAR DASHBOARD --------" << endl;
        cout << "Car  : " << brand << " " << model << endl;
        cout << "Speed: " << speed << " km/h" << endl;
        cout << "Fuel : " << fuel << "%" << endl;
        cout << "-------------------------------" << endl;
    }
};

int main() {
    Car myCar;
    myCar.brand = "Tesla";
    myCar.model = "Model S";

    myCar.displayDashboard();

    cout << "\nAccelerating..." << endl;
    myCar.accelerate();
    myCar.accelerate();
    myCar.accelerate();           

    cout << "\nBraking..." << endl;
    myCar.brake();

    cout << "\nRefueling..." << endl;
    myCar.refuel(10);
    myCar.displayDashboard();

    return 0;
}



























/**
 * Topic: Car Class Simulation
 * File: 07_Car_Class.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি Car বা গাড়ির ক্লাস ডিজাইন করে বাস্তবসম্মত অ্যাক্সিলারেশন (গতি বাড়ানো), 
 * ব্রেকিং (গতি কমানো) এবং রিফুয়েলিং (জ্বালানি ভরা) সিমুলেট করা শিখব।
 * 
 * শেখার বিষয়সমূহ:
 * ১. ক্লাসের মাধ্যমে বাস্তব কোনো বস্তুর স্টেট বা অবস্থা (যেমন- গতি, জ্বালানি) নিয়ন্ত্রণ করা।
 * ২. লিমিট চেক করা (যেমন- গতি সর্বোচ্চ সীমার উপরে যেতে পারবে না, আবার শূন্যের নিচে কমতে পারবে না)।
 */
