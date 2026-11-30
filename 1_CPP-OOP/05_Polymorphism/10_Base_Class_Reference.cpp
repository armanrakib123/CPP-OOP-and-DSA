#include <iostream>
#include <string>

using namespace std;

class Animal {
public:
    virtual void makeSound() {
        cout << "[Animal] Generic animal sound." << endl;
    }
};

class Cat : public Animal {
public:
    void makeSound() override {
        cout << "[Cat] Meow! Meow! 🐱" << endl;
    }
};

// ১. পাস-বাই-ভ্যালু (Object Slicing ঘটবে - পলিমরফিজম কাজ করবে না)
void testValue(Animal obj) {
    obj.makeSound(); // সর্বদা বেস ক্লাসের মেথড রান হবে
}

// ২. পাস-বাই-রেফারেন্স (Object Slicing ঘটবে না - পলিমরফিজম কাজ করবে)
void testReference(Animal& obj) {
    obj.makeSound(); // রান-টাইম পলিমরফিজম অনুযায়ী কাজ করবে
}

int main() {
    cout << "--- Base Class Reference & Object Slicing ---" << endl;

    Cat myCat;

    // ১. পাস-বাই-ভ্যালু দিয়ে চেক (স্লাইসিং হবে)
    cout << "\nTesting Pass-by-Value (Slicing):" << endl;
    testValue(myCat); // Output: [Animal] Generic animal sound.

    // ২. পাস-বাই-রেফারেন্স দিয়ে চেক (পলিমরফিজম সাকসেস)
    cout << "\nTesting Pass-by-Reference (Polymorphic):" << endl;
    testReference(myCat); // Output: [Cat] Meow! Meow!

    return 0;
}


























/**
 * Topic: Base Class Reference & Object Slicing
 * File: 10_Base_Class_Reference.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * পয়েন্টারের মতো Base Class Reference (`Base&`) ব্যবহার করেও আমরা রান-টাইম পলিমরফিজম অর্জন করতে পারি।
 * 
 * অবজেক্ট স্লাইসিং (Object Slicing):
 * - যদি আমরা চাইল্ড ক্লাসের কোনো অবজেক্টকে ভ্যালু দিয়ে (Pass-by-value) প্যারেন্ট ক্লাসের প্যারামিটারে পাস করি, 
 *   তখন চাইল্ডের বাড়তি তথ্যগুলো কেটে বাদ (Slice out) হয়ে যায়। একেই ওওপির ভাষায় Object Slicing বলে। 
 * - এর ফলে পলিমরফিজম নষ্ট হয়ে যায় এবং শুধুমাত্র প্যারেন্ট ক্লাসের অংশটুকুই কপি হয়।
 * 
 * সমাধান:
 * - প্যারামিটার হিসেবে Base Class Reference (`Base&`) অথবা Pointer (`Base*`) ব্যবহার করলে অবজেক্ট স্লাইসিং ঘটে না 
 *   এবং পলিমরফিজম বজায় থাকে।
 */