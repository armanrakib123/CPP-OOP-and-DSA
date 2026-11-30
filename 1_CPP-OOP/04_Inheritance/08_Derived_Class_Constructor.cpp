#include <iostream>
#include <string>

using namespace std;

// Base Class
class Employee {
protected:
    string name;
    int id;

public:
    // Parameterized Constructor
    Employee(string empName, int empId) {
        name = empName;
        id = empId;
        cout << "[Employee Base] Constructor called for " << name << endl;
    }
};

// Derived Class
class Manager : public Employee {
private:
    string department;

public:
    // চাইল্ড ক্লাসের কনস্ট্রাক্টর
    // লক্ষ্য করুন: `Manager(...) : Employee(empName, empId)` দিয়ে আমরা Base ক্লাসকে ভ্যালু পাঠাচ্ছি।
    Manager(string empName, int empId, string dept) : Employee(empName, empId) {
        department = dept;
        cout << "[Manager Derived] Constructor called. Dept: " << department << endl;
    }

    void showDetails() {
        cout << "\nManager Details:" << endl;
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Department: " << department << endl;
    }
};

int main() {
    cout << "--- Initializing Derived Class ---" << endl;

    // Manager এর অবজেক্ট তৈরি করছি এবং ৩টি প্যারামিটার পাঠাচ্ছি। 
    // এর মধ্যে প্রথম ২টি Employee (Base) এ চলে যাবে।
    Manager mgr("Alice", 101, "Engineering");

    mgr.showDetails();

    return 0;
}





























/**
 * Topic: Parameterized Base Class Constructor
 * File: 08_Derived_Class_Constructor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যখন Base ক্লাসে কোনো Default কনস্ট্রাক্টর (প্যারামিটার ছাড়া) থাকে না, অর্থাৎ প্যারামিটারযুক্ত 
 * কনস্ট্রাক্টর থাকে, তখন Child ক্লাসের অবজেক্ট তৈরি করার সময় কম্পাইলার কনফিউজড হয়ে যায় যে 
 * Base ক্লাসে কী ভ্যালু পাঠাবে!
 * 
 * সমাধান:
 * Child ক্লাসের কনস্ট্রাক্টর থেকে Member Initializer List ব্যবহার করে Base ক্লাসের কনস্ট্রাক্টরকে 
 * কল করে ডেটা পাস করতে হয়।
 * 
 * সিনট্যাক্স: `Child(int a, int b) : Base(a) { ... }`
 */