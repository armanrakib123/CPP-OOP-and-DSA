#include <iostream>
#include <string>

using namespace std;

// ১. Grandparent Class (বেস জেনারেশন)
class Person {
protected:
    string name;

public:
    Person(string n) {
        name = n;
        cout << "[Person Constructor] Initialized Name: " << name << endl;
    }
    ~Person() {
        cout << "[Person Destructor] Cleaned up Person resources for " << name << endl;
    }
};

// ২. Parent Class (মধ্যবর্তী জেনারেশন)
class Employee : public Person {
protected:
    double salary;

public:
    // চেইনিং: Person(n) কল করে নাম পাস করা হচ্ছে
    Employee(string n, double s) : Person(n) {
        salary = s;
        cout << "[Employee Constructor] Initialized Salary: $" << salary << endl;
    }
    ~Employee() {
        cout << "[Employee Destructor] Cleaned up Employee resources." << endl;
    }
};

// ৩. Child Class (সর্বশেষ জেনারেশন)
class TechLead : public Employee {
private:
    int teamSize;

public:
    // চেইনিং: Employee(n, s) কল করে প্যারেন্ট ক্লাসে প্যারামিটার পাস করা হচ্ছে
    TechLead(string n, double s, int ts) : Employee(n, s) {
        teamSize = ts;
        cout << "[TechLead Constructor] Initialized Team Size: " << teamSize << endl;
    }
    ~TechLead() {
        cout << "[TechLead Destructor] Cleaned up TechLead resources." << endl;
    }
};

int main() {
    cout << "--- Starting Constructor Chaining ---" << endl;
    {
        // TechLead এর অবজেক্ট তৈরি (একটি লোকাল ব্লকের ভেতরে যাতে ডেসট্রাক্টর কল অবজার্ভ করা যায়)
        TechLead lead("Sabbir", 120000.0, 8);
    }
    cout << "--- Scope Ended, Object Destroyed ---" << endl;

    return 0;
}



























/**
 * Topic: Constructor Chaining in Multilevel Inheritance
 * File: 10_Constructor_Chaining.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Constructor Chaining (কনস্ট্রাক্টর চেইনিং) হলো এমন একটি প্রক্রিয়া যেখানে অবজেক্ট তৈরির সময় 
 * ক্লাসের উত্তরাধিকার চেইন (Inheritance Chain) বরাবর কনস্ট্রাক্টরগুলো একে অপরকে কল করে।
 * 
 * রুলস:
 * ১. মাল্টিলেভেল ইনহেরিটেন্সে চাইল্ড ক্লাসের কনস্ট্রাক্টর সবার আগে ট্রিগারড হয়, কিন্তু নিজে সম্পন্ন হওয়ার আগে 
 *    সে তার ইমিডিয়েট প্যারেন্ট ক্লাসের কনস্ট্রাক্টরকে কল করে।
 * ২. প্যারেন্ট ক্লাস আবার তার প্যারেন্টকে (Grandparent) কল করে। 
 * ৩. ফলে সবার শেষে থাকা বেস (Grandparent) ক্লাসটি সবার আগে তার এক্সিকিউশন শেষ করে, এবং সবার শেষে চাইল্ড ক্লাসটি সম্পন্ন হয়।
 * ৪. ডেসট্রাক্টরের (Destructor) ক্ষেত্রে চেইনিং সম্পূর্ণ উল্টো অর্ডারে (Reverse Order) ঘটে। 
 *    প্রথমে চাইল্ড ডেসট্রাক্টর, তারপর প্যারেন্ট, এবং সবার শেষে গ্র্যান্ডপ্যারেন্ট ডেসট্রাক্টর কল হয়।
 */