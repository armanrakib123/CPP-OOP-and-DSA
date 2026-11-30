#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ১. Base Class (Abstract)
class Vehicle {
protected:
    string brand;

public:
    Vehicle(string b) : brand(b) {}

    virtual void startEngine() = 0;
    virtual void stopEngine() = 0;

    string getBrand() const { return brand; }
    virtual ~Vehicle() {}
};

// ২. Car Class
class Car : public Vehicle {
public:
    Car(string b) : Vehicle(b) {}

    void startEngine() override {
        cout << "[Car] " << brand << "'s smooth engine started: Vrooooom..." << endl;
    }

    void stopEngine() override {
        cout << "[Car] " << brand << "'s engine switched off smoothly." << endl;
    }
};

// ৩. Motorcycle Class
class Motorcycle : public Vehicle {
public:
    Motorcycle(string b) : Vehicle(b) {}

    void startEngine() override {
        cout << "[Motorcycle] " << brand << "'s loud engine started: Pop-pop-vrooom! 🏍️" << endl;
    }

    void stopEngine() override {
        cout << "[Motorcycle] " << brand << "'s engine switched off with a rumble." << endl;
    }
};

// পলিমরফিক ড্রাইভার ফাংশন
void testDrive(Vehicle* vehicle) {
    cout << "\nTesting vehicle: " << vehicle->getBrand() << endl;
    vehicle->startEngine(); // Dynamic Dispatch!
    vehicle->stopEngine();
}

int main() {
    cout << "--- Vehicle Polymorphism Simulation ---" << endl;

    Car myToyota("Toyota Camry");
    Motorcycle myHarley("Harley Davidson");

    // পলিমরফিক পয়েন্টার দিয়ে ড্রাইভ টেস্ট
    testDrive(&myToyota);
    testDrive(&myHarley);

    return 0;
}



























/**
 * Topic: Vehicle Polymorphism (Domain Modeling)
 * File: 15_Vehicle_Polymorphism.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা যানবাহনের স্টার্ট ও স্টপ ইন্টারেকশন মডেল করার জন্য পলিমরফিজম ব্যবহার করব।
 * 
 * জেনারেশন লেভেল:
 *              [ Vehicle ] (Abstract Base)
 *             /          \
 *          [ Car ]     [ Motorcycle ]
 * 
 * রুলস:
 * ১. `Vehicle` ক্লাসে পিওর ভার্চুয়াল মেথড `startEngine()` এবং `stopEngine()` থাকবে।
 * ২. `Car` ও `Motorcycle` তাদের নিজ নিজ ইঞ্জিন স্টার্ট করার সাউন্ড বা লজিক ওভাররাইড করবে।
 * ৩. একটি পলিমরফিক টেস্ট ড্রাইভার দিয়ে আমরা এদেরকে কন্ট্রোল করব।
 */