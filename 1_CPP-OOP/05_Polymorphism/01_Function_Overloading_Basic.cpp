#include <iostream>
#include <string>

using namespace std;

class Calculator {
public:
    // ১. দুটি পূর্ণসংখ্যা যোগ করার মেথড
    int add(int a, int b) {
        cout << "[Int Add] called" << endl;
        return a + b;
    }

    // ২. তিনটি পূর্ণসংখ্যা যোগ করার মেথড (প্যারামিটার সংখ্যা ভিন্ন)
    int add(int a, int b, int c) {
        cout << "[Three Ints Add] called" << endl;
        return a + b + c;
    }

    // ৩. দুটি দশমিক সংখ্যা যোগ করার মেথড (প্যারামিটার ডাটা টাইপ ভিন্ন)
    double add(double a, double b) {
        cout << "[Double Add] called" << endl;
        return a + b;
    }

    // ৪. দুটি স্ট্রিং কনক্যাটিনেট করার মেথড
    string add(string a, string b) {
        cout << "[String Add] called" << endl;
        return a + b;
    }
};

int main() {
    cout << "--- Function Overloading Basic ---" << endl;
    Calculator calc;

    // কম্পাইলার কল করার সময় প্যারামিটার দেখে ডিসাইড করবে কোন মেথডটি রান হবে
    cout << "Result 1: " << calc.add(5, 10) << endl;         // add(int, int) কল হবে
    cout << "Result 2: " << calc.add(5, 10, 15) << endl;     // add(int, int, int) কল হবে
    cout << "Result 3: " << calc.add(2.5, 4.5) << endl;      // add(double, double) কল হবে
    cout << "Result 4: " << calc.add("Hello ", "World!") << endl; // add(string, string) কল হবে

    return 0;
}





























/**
 * Topic: Function Overloading (Compile-Time Polymorphism)
 * File: 01_Function_Overloading_Basic.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Polymorphism (পলিমরফিজম) শব্দের অর্থ হলো "বহুরূপতা" (Many Forms)। 
 * এটি দুই ধরণের হয়:
 * ১. Compile-Time / Static Polymorphism (কম্পাইল-টাইম পলিমরফিজম)
 * ২. Run-Time / Dynamic Polymorphism (রান-টাইম পলিমরফিজম)
 * 
 * Function Overloading (ফাংশন ওভারলোডিং) হলো কম্পাইল-টাইম পলিমরফিজমের অন্যতম একটি উদাহরণ।
 * 
 * সংজ্ঞা:
 * - যখন একই ক্লাসে বা স্কোপে একই নামের একাধিক ফাংশন থাকে, কিন্তু তাদের প্যারামিটার লিস্ট 
 *   (প্যারামিটারের সংখ্যা বা টাইপ) ভিন্ন হয়, তখন তাকে Function Overloading বলে।
 * - রিটার্ন টাইপ ভিন্ন করে কখনো ফাংশন ওভারলোড করা যায় না।
 */