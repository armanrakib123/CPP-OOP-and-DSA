#include <iostream>
using namespace std;

// ১. Abstract Base Class
class SmartDevice {
public:
    // পিওর ভার্চুয়াল ফাংশন (SmartDevice এর নিজস্ব কোনো অন বা অফ মেকানিজম নেই, তাই এটি পিওর ভার্চুয়াল)
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;

    // সাধারণ মেথডও থাকতে পারে
    void showStatus() {
        cout << "Device status: Active" << endl;
    }
};

// ২. Concrete Derived Class (অবশ্যই পিওর ভার্চুয়াল ফাংশন ওভাররাইড করতে হবে)
class SmartBulb : public SmartDevice {
public:
    void turnOn() override {
        cout << "[SmartBulb] Bulb is glowing. Light on! 💡" << endl;
    }

    void turnOff() override {
        cout << "[SmartBulb] Bulb power cut. Light off!" << endl;
    }
};

int main() {
    cout << "--- Pure Virtual Functions Example ---" << endl;

    // SmartDevice device; // ERROR! অ্যাবস্ট্রাক্ট ক্লাসের অবজেক্ট সরাসরি ডিফাইন করা অবৈধ।

    // চাইল্ড ক্লাসের অবজেক্ট তৈরি করা যাবে
    SmartBulb bulb;
    
    // প্যারেন্ট পয়েন্টার দিয়ে অ্যাক্সেস
    SmartDevice* devicePtr = &bulb;

    devicePtr->turnOn();
    devicePtr->showStatus();
    devicePtr->turnOff();

    return 0;
}





























/**
 * Topic: Pure Virtual Functions & Abstract Classes
 * File: 06_Pure_Virtual_Function.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Pure Virtual Function (পিওর ভার্চুয়াল ফাংশন) কী?
 * - এমন একটি ভার্চুয়াল ফাংশন যার কোনো ডেফিনিশন (বডি) বেস ক্লাসে থাকে না, শুধুমাত্র ডিক্লেয়ারেশন থাকে 
 *   এবং ডিক্লেয়ারেশনের শেষে `= 0` লিখে দেওয়া হয়।
 * - সিনট্যাক্স: `virtual void functionName() = 0;`
 * 
 * Abstract Class (অ্যাবস্ট্রাক্ট ক্লাস):
 * - যে ক্লাসে অন্তত একটি পিওর ভার্চুয়াল ফাংশন থাকে, তাকে Abstract Class বা অ্যাবস্ট্রাক্ট ক্লাস বলে।
 * - অ্যাবস্ট্রাক্ট ক্লাসের সরাসরি কোনো অবজেক্ট তৈরি করা যায় না।
 * - চাইল্ড ক্লাস যদি এই ক্লাসকে ইনহেরিট করে, তবে তাকে অবশ্যই পিওর ভার্চুয়াল ফাংশনটি ওভাররাইড করতে হবে। 
 *   নতুবা চাইল্ড ক্লাসটিও অ্যাবস্ট্রাক্ট হয়ে যাবে এবং তারও অবজেক্ট বানানো যাবে না।
 */
