#include <iostream>
#include <string>

using namespace std;

class Rectangle {
public:
    int width;
    int height;

    Rectangle(int w, int h) {
        width = w;
        height = h;
    }

    int getArea() {
        return width * height;
    }

    void display() {
        cout << "Rectangle [" << width << " x " << height << "] Area: " << getArea() 
             << " | Address: " << this << endl;
    }
};

int main() {
    // ১. মূল অবজেক্ট (Source Object) তৈরি করা হলো
    Rectangle rect1(10, 5);
    cout << "Original Object (rect1):" << endl;
    rect1.display();

    cout << "-----------------------------------------------" << endl;

    // ২. Copy Initialization (তৈরি করার সাথে সাথে কপি করা)
    // এটি ব্যাকগ্রাউন্ডে ডিফল্ট কপি কনস্ট্রাক্টর কল করে।
    cout << "\nCreating rect2 by copy initializing from rect1..." << endl;
    Rectangle rect2 = rect1; // অথবা Rectangle rect2(rect1);
    cout << "Copied Object (rect2):" << endl;
    rect2.display();

    cout << "-----------------------------------------------" << endl;

    // ৩. Copy Assignment (আগে তৈরি অবজেক্টে কপি অ্যাসাইন করা)
    cout << "\nCreating rect3 and then assigning rect1 to it..." << endl;
    Rectangle rect3(2, 2); // আগে একটা অবজেক্ট বানালাম
    cout << "Before Assignment (rect3):" << endl;
    rect3.display();

    rect3 = rect1; // অ্যাসাইনমেন্ট অপারেটর দিয়ে কপি করা হলো
    cout << "After Assignment (rect3):" << endl;
    rect3.display();

    cout << "-----------------------------------------------" << endl;

    // ৪. প্রুফ চেক: কপি অবজেক্টের সাইজ চেঞ্জ করলে মূল অবজেক্ট চেঞ্জ হয় কি?
    cout << "\nModifying rect2 width to 50..." << endl;
    rect2.width = 50;

    cout << "rect1 width: " << rect1.width << " (Original remains 10)" << endl;
    cout << "rect2 width: " << rect2.width << " (Copied changes to 50)" << endl;

    return 0;
}


























/**
 * Topic: Object Copying Basics
 * File: 19_Object_Copy_Basic.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ একটি অবজেক্ট থেকে আরেকটি অবজেক্টে কীভাবে ডেটা কপি হয়, তা বোঝা খুবই গুরুত্বপূর্ণ। 
 * ডিফল্টভাবে, C++ প্রতিটি মেম্বার ভ্যারিয়েবলের মান কপি করে দেয় (যাকে Member-wise copy বা Shallow Copy বলা হয়)।
 * 
 * শেখার বিষয়সমূহ:
 * ১. Copy Initialization: অবজেক্ট তৈরির সময় অন্য একটি অবজেক্টের মান সরাসরি কপি করা। 
 *    যেমন: `Player p2 = p1;` অথবা `Player p2(p1);`
 * ২. Copy Assignment: দুটি অবজেক্ট আগেই তৈরি হয়ে যাওয়ার পর মান অ্যাসাইন করা। 
 *    যেমন: `p2 = p1;`
 * ৩. মেমরি ভেরিফিকেশন: কপি করা অবজেক্টটির ডেটা এক হলেও তার মেমরি অ্যাড্রেস সম্পূর্ণ ভিন্ন হয়।
 */
