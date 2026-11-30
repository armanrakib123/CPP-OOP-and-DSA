#include <iostream>
#include <string>

using namespace std;

class Student {
public:
    string name;
    int roll;
    double gpa;

    void printDetails() {
        cout << "Name: " << name << ", Roll: " << roll << ", GPA: " << gpa << endl;
        cout << "Memory Address of this Object: " << this << endl;
        cout << "-----------------------------------------------" << endl;
    }
};

int main() {
    Student student1;
    student1.name = "Rahim";
    student1.roll = 101;
    student1.gpa = 3.85;

    Student student2;
    student2.name = "Karim";
    student2.roll = 102;
    student2.gpa = 3.92;

    Student student3;
    student3.name = "Fahima";
    student3.roll = 103;
    student3.gpa = 4.00;

    cout << "Displaying details for Student 1:" << endl;
    student1.printDetails();

    cout << "Displaying details for Student 2:" << endl;
    student2.printDetails();

    cout << "Displaying details for Student 3:" << endl;
    student3.printDetails();

    cout << "Modifying student1's name to 'Rahim Ahmed'..." << endl;
    student1.name = "Rahim Ahmed";

    cout << "\nAfter Modification:" << endl;
    cout << "student1 Name: " << student1.name << endl;
    cout << "student2 Name: " << student2.name << endl;

    return 0;
}




























/**
 * Topic: Creating Multiple Objects
 * File: 02_Create_Multiple_Objects.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলটিতে আমরা শিখব কীভাবে একই Class থেকে একাধিক (Multiple) Object তৈরি করা যায়।
 * 
 * গুরুত্বপূর্ণ বিষয়সমূহ:
 * ১. প্রতিটি অবজেক্টের নিজস্ব আলাদা মেমরি স্পেস থাকে। 
 * ২. একটি অবজেক্টের ডেটা পরিবর্তন করলে অন্য অবজেক্টের ডেটায় কোনো প্রভাব পড়ে না। 
 *    যেমন: 'student1' এর নাম পরিবর্তন করলে 'student2' এর নাম পরিবর্তন হবে না।
 * ৩. অবজেক্টগুলোর মেমরি অ্যাড্রেস ভিন্ন হয়, যা প্রমাণ করে তারা সম্পূর্ণ আলাদা সত্তা (entity)।
 */