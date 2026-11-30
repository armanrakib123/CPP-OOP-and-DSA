#include <iostream>
#include <string>

using namespace std;

// ১. Base Class (প্যারেন্ট ক্লাস)
class Animal {
public:
    string name;

    void eat() {
        cout << name << " is eating food." << endl;
    }

    void sleep() {
        cout << name << " is sleeping. Zzz..." << endl;
    }
};

// ২. Derived Class (চাইল্ড ক্লাস)
// Dog ক্লাসটি Animal ক্লাসকে ইনহেরিট (inherit) করছে
class Dog : public Animal {
public:
    // চাইল্ড ক্লাসের নিজস্ব মেথড
    void bark() {
        cout << name << " is barking! Woof! Woof!" << endl;
    }
};

int main() {
    cout << "--- Single Inheritance Example ---" << endl;
    
    // Dog ক্লাসের অবজেক্ট তৈরি
    Dog myDog;
    myDog.name = "Buddy"; // `name` প্রপার্টিটি Animal ক্লাস থেকে এসেছে

    // ১. Parent ক্লাসের মেথড কল করা (Reusability)
    myDog.eat();
    myDog.sleep();

    // ২. নিজস্ব মেথড কল করা
    myDog.bark();

    return 0;
}






























/**
 * Topic: Single Inheritance
 * File: 01_Single_Inheritance.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Inheritance (ইনহেরিটেন্স) বা উত্তরাধিকার হলো Object-Oriented Programming এর অন্যতম শক্তিশালী বৈশিষ্ট্য।
 * এর মূল উদ্দেশ্য হলো 'Code Reusability' বা একই কোড বারবার না লিখে পুনরায় ব্যবহার করা।
 * 
 * Single Inheritance (সিঙ্গেল ইনহেরিটেন্স):
 * - যখন একটি ক্লাস (Derived বা Child Class) শুধুমাত্র একটি মাত্র ক্লাস (Base বা Parent Class) থেকে 
 *   বৈশিষ্ট্য (Properties) এবং মেথড (Functions) গ্রহণ করে, তখন তাকে Single Inheritance বলে।
 * 
 * সিনট্যাক্স: `class ChildClass : public ParentClass { ... };`
 * 
 * রুলস:
 * ১. Parent ক্লাসের `public` এবং `protected` মেম্বারগুলো Child ক্লাসে চলে আসে।
 * ২. Parent ক্লাসের `private` মেম্বারগুলো Child ক্লাসে ইনহেরিট হয় না (এক্সেস করা যায় না)।
 */