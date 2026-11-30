#include <iostream>
#include <string>

using namespace std;

// লেভেল ১: Base Class
class Animal {
protected:
    string name;
    int age;

public:
    Animal(string n, int a) : name(n), age(a) {}

    void sleep() {
        cout << name << " is sleeping." << endl;
    }
};

// লেভেল ২: Mammal (Hierarchical child 1)
class Mammal : public Animal {
protected:
    bool hasFur;

public:
    Mammal(string n, int a, bool fur) : Animal(n, a), hasFur(fur) {}

    void walk() {
        cout << name << " is walking on land." << endl;
    }
};

// লেওয়েল ২: Bird (Hierarchical child 2)
class Bird : public Animal {
protected:
    double wingSpan;

public:
    Bird(string n, int a, double ws) : Animal(n, a), wingSpan(ws) {}

    void fly() {
        cout << name << " is flying with a wingspan of " << wingSpan << " meters." << endl;
    }
};

// লেভেল ৩: Specialized classes (Dog)
class Dog : public Mammal {
public:
    Dog(string n, int a, bool fur) : Mammal(n, a, fur) {}

    void bark() {
        cout << name << " says: Woof! Woof!" << endl;
    }
};

// লেভেল ৩: Specialized classes (Eagle)
class Eagle : public Bird {
public:
    Eagle(string n, int a, double ws) : Bird(n, a, ws) {}

    void hunt() {
        cout << name << " is scanning the ground for prey." << endl;
    }
};

int main() {
    cout << "--- Animal Hierarchy Simulation ---" << endl;

    // কুকুরের অবজেক্ট
    cout << "\nCreating Dog..." << endl;
    Dog myDog("Buddy", 3, true);
    myDog.sleep(); // Animal ক্লাস থেকে
    myDog.walk();  // Mammal ক্লাস থেকে
    myDog.bark();  // Dog ক্লাসের নিজস্ব

    // ঈগলের অবজেক্ট
    cout << "\nCreating Eagle..." << endl;
    Eagle myEagle("SkyLord", 5, 2.1);
    myEagle.sleep(); // Animal ক্লাস থেকে
    myEagle.fly();   // Bird ক্লাস থেকে
    myEagle.hunt();  // Eagle ক্লাসের নিজস্ব

    return 0;
}
























/**
 * Topic: Animal Hierarchy (Domain modeling)
 * File: 13_Animal_Hierarchy.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা ইনহেরিটেন্সের বাস্তব প্রয়োগ দেখানোর জন্য একটি ডোমেইন মডেল 'Animal Hierarchy' ডিজাইন করব।
 * 
 * জেনারেশন লেভেল:
 *               [ Animal ] (Base)
 *              /          \
 *         [ Mammal ]      [ Bird ] (Hierarchical)
 *            |               |
 *         [ Dog ]         [ Eagle ] (Specialization)
 * 
 * রুলস:
 * ১. `Animal` ক্লাসে কমন প্রোপার্টি (name, age) থাকবে।
 * ২. `Mammal` এ স্তন্যপায়ী প্রাণীর বৈশিষ্ট্য (hasFur) থাকবে।
 * ৩. `Bird` এ পাখির বৈশিষ্ট্য (wingSpan) থাকবে।
 * ৪. `Dog` এবং `Eagle` যথাক্রমে তাদের প্যারেন্ট ক্লাসকে এক্সটেন্ড বা ইনহেরিট করবে।
 */