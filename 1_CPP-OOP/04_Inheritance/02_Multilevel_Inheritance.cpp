#include <iostream>
#include <string>

using namespace std;

// লেভেল ১: Base Class (দাদা)
class Vehicle {
public:
    void startEngine() {
        cout << "[Vehicle] Engine started... Vroom Vroom!" << endl;
    }
};

// লেভেল ২: Intermediate Class (বাবা)
// Vehicle কে ইনহেরিট করছে
class FourWheeler : public Vehicle {
public:
    void driveWithFourWheels() {
        cout << "[FourWheeler] Driving smoothly on 4 wheels." << endl;
    }
};

// লেভেল ৩: Derived Class (নাতি)
// FourWheeler কে ইনহেরিট করছে
class SportsCar : public FourWheeler {
public:
    void activateTurbo() {
        cout << "[SportsCar] Turbo Boost Activated! 🏎️💨" << endl;
    }
};

int main() {
    cout << "--- Multilevel Inheritance Example ---" << endl;
    
    // লেভেল ৩ এর অবজেক্ট তৈরি
    SportsCar myFerrari;

    // ১. লেভেল ১ (দাদা) এর মেথড কল
    myFerrari.startEngine();

    // ২. লেভেল ২ (বাবা) এর মেথড কল
    myFerrari.driveWithFourWheels();

    // ৩. লেভেল ৩ (নিজের) মেথড কল
    myFerrari.activateTurbo();

    return 0;
}


































/**
 * Topic: Multilevel Inheritance
 * File: 02_Multilevel_Inheritance.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Multilevel Inheritance (মাল্টিলেভেল ইনহেরিটেন্স) মানে হলো একাধিক স্তরের বা জেনারেশনের উত্তরাধিকার।
 * 
 * লজিক:
 * - ধরুন একটি Base ক্লাস আছে `A` (দাদা)।
 * - `B` (বাবা) ক্লাসটি `A` কে ইনহেরিট করল।
 * - এরপর `C` (নাতি) ক্লাসটি আবার `B` কে ইনহেরিট করল।
 * - এর ফলে `C` ক্লাসের মধ্যে `B` (বাবা) এবং `A` (দাদা) উভয়ের বৈশিষ্ট্য বা মেথডগুলো চলে আসবে।
 * 
 * রিয়েল-লাইফ উদাহরণ: 
 * Vehicle (গাড়ি) -> FourWheeler (চার চাকার গাড়ি) -> Car (প্রাইভেট কার)
 */