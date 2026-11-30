#include <iostream>
#include <string>

using namespace std;

class Student {
public:
    string name;
    int roll;
    double gpa;

    void display() {
        cout << "Roll: " << roll << " | Name: " << name << " | GPA: " << gpa << endl;
    }
};

int main() {
    const int SIZE = 3;
    Student students[SIZE];

    students[0].name = "Sakib";
    students[0].roll = 1;
    students[0].gpa = 3.91;

    students[1].name = "Tamim";
    students[1].roll = 2;
    students[1].gpa = 3.75;

    students[2].name = "Mushfiq";
    students[2].roll = 3;
    students[2].gpa = 3.98;

    cout << "--- List of All Students ---" << endl;
    for (int i = 0; i < SIZE; i++) {
        students[i].display();
    }
    cout << "----------------------------" << endl;

    Student topStudent = students[0]; 

    for (int i = 1; i < SIZE; i++) {
        if (students[i].gpa > topStudent.gpa) {
            topStudent = students[i];
        }
    }

    cout << "\nTop Student Details:" << endl;
    cout << "Name: " << topStudent.name << " with GPA: " << topStudent.gpa << endl;

    return 0;
}


























/**
 * Topic: Array of Objects
 * File: 11_Create_Object_Array.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা শিখব কীভাবে অবজেক্টের একটি ফিক্সড-সাইজ অ্যারে (Array of Objects) তৈরি করতে হয়।
 * বাস্তব প্রজেক্টে বা ইন্টারভিউতে অনেক সময় আমাদের একই টাইপের একাধিক অবজেক্টকে একটি গ্রুপ হিসেবে হ্যান্ডেল করতে হয়।
 * 
 * শেখার বিষয়সমূহ:
 * ১. অবজেক্ট অ্যারে ডিক্লেয়ার এবং ইনিশিয়ালাইজ করার নিয়ম।
 * ২. লুপ ব্যবহার করে অবজেক্ট অ্যারের ওপর ট্রাভার্স (Traverse/Iterate) করা।
 * ৩. অবজেক্ট অ্যারে থেকে নির্দিষ্ট শর্ত অনুযায়ী কোনো অবজেক্ট খুঁজে বের করা (যেমন- সর্বোচ্চ GPA প্রাপ্ত স্টুডেন্ট)।
 */