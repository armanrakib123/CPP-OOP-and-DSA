#include <iostream>
using namespace std;

class Base {
public:
    // ভার্চুয়াল মেথড ঘোষণা করা হলো
    virtual void display() {
        cout << "[Base display] Inside Base class." << endl;
    }

    // নন-ভার্চুয়াল মেথড (তুলনা করার জন্য)
    void show() {
        cout << "[Base show] Non-virtual method inside Base." << endl;
    }
};

class Derived : public Base {
public:
    // মেথড ওভাররাইডিং
    void display() override { // C++11 এর 'override' কি-ওয়ার্ডটি ভালো প্র্যাকটিস
        cout << "[Derived display] Overridden inside Derived class." << endl;
    }

    void show() {
        cout << "[Derived show] Overridden non-virtual inside Derived." << endl;
    }
};

int main() {
    cout << "--- Virtual Function & Dynamic Binding ---" << endl;

    Derived derivedObj;
    Base* basePtr = &derivedObj; // Base Pointer pointing to Derived Object

    // ১. ভার্চুয়াল মেথড কল: রান-টাইমে ডিসাইড হবে এবং চাইল্ডের মেথড রান হবে (Dynamic Binding)
    cout << "Calling virtual method:" << endl;
    basePtr->display(); // Output: [Derived display]

    // ২. নন-ভার্চুয়াল মেথড কল: স্ট্যাটিক বাইন্ডিং এর কারণে প্যারেন্ট ক্লাসের মেথড রান হবে
    cout << "\nCalling non-virtual method:" << endl;
    basePtr->show();    // Output: [Base show]

    return 0;
}





























/**
 * Topic: Virtual Functions & Late Binding (Dynamic Binding)
 * File: 05_Virtual_Function_Basic.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * আগের ফাইলে আমরা দেখেছি যে প্যারেন্ট ক্লাসের পয়েন্টার চাইল্ড অবজেক্ট নির্দেশ করলেও চাইল্ডের ওভাররাইড করা 
 * মেথডটি কল হচ্ছিল না। এই সমস্যার সমাধানই হলো `virtual` ফাংশন।
 * 
 * Virtual Function:
 * - প্যারেন্ট ক্লাসের যে মেথডটির শুরুতে `virtual` কি-ওয়ার্ড থাকে, তাকে ভার্চুয়াল ফাংশন বলে।
 * - ভার্চুয়াল ফাংশন কম্পাইলারকে নির্দেশ দেয় যে এই মেথডের জন্য যেন Compile-Time এ বাইন্ডিং (Early Binding) না করে 
 *   Run-Time এ বাইন্ডিং (Late Binding / Dynamic Binding) করা হয়।
 * - এর ফলে, রান-টাইমে পয়েন্টারটি আসলে কোন অবজেক্টকে পয়েন্ট করে আছে, তার ওপর ভিত্তি করে মেথড কল হয়।
 */