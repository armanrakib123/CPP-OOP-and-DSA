#include <iostream>
#include <string>
using namespace std;

class Laptop {
public:
    
    string brand;
    string model;
    int ram;
    double price; 

    void displaySpecifications() {
        cout << "--- Laptop Specifications ---" << endl;
        cout << "Brand: " << brand << endl;
        cout << "Model: " << model << endl;
        cout << "RAM: " << ram << " GB" << endl;
        cout << "Price: $" << price << endl;
        cout << "-----------------------------" << endl;
    }
};

int main() {
    Laptop myLaptop;

    myLaptop.brand = "Apple";
    myLaptop.model = "MacBook Pro M3";
    myLaptop.ram = 16;
    myLaptop.price = 1999.99;

    myLaptop.displaySpecifications();

    return 0;
}
















/**
 * Topic: Class and Object Fundamentals
 * 
 * ১. Class কী?
 *    Class হলো একটি ব্লুপ্রিন্ট (blueprint) বা নকশা। এটি বাস্তব জগতের কোনো বস্তুর বৈশিষ্ট্য (Attributes/Variables) 
 *    এবং কাজ (Behaviors/Methods) ডিফাইন করে। Class নিজে কোনো মেমরি দখল করে না।
 * 
 * ২. Object কী?
 *    Object হলো Class-এর একটি ইনস্ট্যান্স (Instance) বা বাস্তব রূপ। যখন আমরা একটি Object তৈরি করি, 
 *    তখন মেমরিতে তার জন্য জায়গা বরাদ্দ হয়।
 * 
 * ৩. Access Specifiers:
 *    - public: ক্লাসের বাইরের যেকোনো জায়গা থেকে সরাসরি অ্যাক্সেস করা যায়।
 *    - private: শুধুমাত্র ক্লাসের ভেতরের ফাংশন থেকেই অ্যাক্সেস করা যায় (বাইরে থেকে সুরক্ষিত)।
 */


// ১. এখানে আমরা 'Laptop' নামে একটি Class ডিফাইন করছি।
// Class এর নাম সবসময় PascalCase (প্রথম অক্ষর বড় হাতের) হওয়া একটি FAANG standard/best practice.