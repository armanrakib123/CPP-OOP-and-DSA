#include <iostream>

using namespace std;

class Point {
public:
    int x;
    int y;

    // ১. ওভারলোড ১: Default Constructor (কোনো প্যারামিটার নেই)
    Point() {
        x = 0;
        y = 0;
        cout << "[Overload 1] Default point created: (" << x << ", " << y << ")" << endl;
    }

    // ২. ওভারলোড ২: ১টি প্যারামিটার যুক্ত কনস্ট্রাক্টর
    Point(int val) {
        x = val;
        y = val;
        cout << "[Overload 2] Single-val point created: (" << x << ", " << y << ")" << endl;
    }

    // ৩. ওভারলোড ৩: ২টি প্যারামিটার যুক্ত কনস্ট্রাক্টর
    Point(int xVal, int yVal) {
        x = xVal;
        y = yVal;
        cout << "[Overload 3] Custom coordinate point created: (" << x << ", " << y << ")" << endl;
    }

    void display() {
        cout << "Coordinates: (" << x << ", " << y << ")" << endl;
        cout << "------------------------------------------" << endl;
    }
};

int main() {
    // ১. কোনো মান ছাড়া অবজেক্ট তৈরি
    cout << "Instantiating p1:" << endl;
    Point p1; // Overload 1
    p1.display();

    // ২. ১টি মান দিয়ে অবজেক্ট তৈরি
    cout << "Instantiating p2:" << endl;
    Point p2(10); // Overload 2
    p2.display();

    // ৩. ২টি মান দিয়ে অবজেক্ট তৈরি
    cout << "Instantiating p3:" << endl;
    Point p3(15, 25); // Overload 3
    p3.display();

    return 0;
}


























/**
 * Topic: Constructor Overloading
 * File: 05_Constructor_Overloading.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * একটি ক্লাসে ভিন্ন ভিন্ন প্যারামিটার তালিকা (parameter list) নিয়ে একাধিক কনস্ট্রাক্টর ডিফাইন করার পদ্ধতিকে 
 * Constructor Overloading বলা হয়।
 * 
 * রুলস:
 * ১. প্রতিটি ওভারলোডেড কনস্ট্রাক্টরের প্যারামিটার সংখ্যা অথবা প্যারামিটারের টাইপ (Data type) আলাদা হতে হবে।
 * ২. কম্পাইলার অবজেক্ট তৈরির সময় প্যারামিটারের সংখ্যা ও টাইপ ম্যাচ করে স্বয়ংক্রিয়ভাবে সঠিক কনস্ট্রাক্টরটি সিলেক্ট করে।
 * 
 * বাস্তব উদাহরণ:
 * একটি 'Point' (স্থানাঙ্ক) ক্লাস তৈরি করছি যা ৩ উপায়ে কনস্ট্রাক্ট করা যাবে:
 * - কোনো আর্গুমেন্ট ছাড়া (Default): মূল বিন্দু (0, 0) সেট করবে।
 * - ১টি আর্গুমেন্ট দিয়ে: এক্স এবং ওয়াই দুটির মানই এক হবে (val, val)।
 * - ২টি আর্গুমেন্ট দিয়ে: এক্স এবং ওয়াই এর কাস্টম মান সেট করবে (x, y)।
 */