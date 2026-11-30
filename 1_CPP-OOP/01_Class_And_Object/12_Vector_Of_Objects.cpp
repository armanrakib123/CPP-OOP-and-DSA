#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Employee {
public:
    string name;
    string role;
    double salary;

    Employee(string empName, string empRole, double empSalary) {
        name = empName;
        role = empRole;
        salary = empSalary;
    }

    void display() const {
        cout << "Name: " << name << " | Role: " << role << " | Salary: $" << salary << endl;
    }
};

int main() {
    vector<Employee> employeeList;

    employeeList.push_back(Employee("Alim", "Frontend Developer", 5000));
    employeeList.push_back(Employee("Babul", "Backend Developer", 6000));

    employeeList.emplace_back("Cathy", "DevOps Engineer", 7000);

    cout << "Total Employees: " << employeeList.size() << "\n" << endl;

    cout << "--- Employee Directory ---" << endl;
    for (const auto &emp : employeeList) {
        emp.display();
    }
    cout << "--------------------------" << endl;

    cout << "\nAdding a new manager to the list..." << endl;
    employeeList.emplace_back("David", "Engineering Manager", 12000);

    cout << "Updated Employee Directory (Total: " << employeeList.size() << "):" << endl;
    for (const auto &emp : employeeList) {
        emp.display();
    }

    return 0;
}
























/**
 * Topic: Dynamic Array - std::vector of Objects
 * File: 12_Vector_Of_Objects.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ সাধারণত রিয়াল-ওয়ার্ল্ড কোডিং এবং প্রতিযোগিতামূলক প্রোগ্রামিং (Competitive Programming/FAANG Interviews) এ 
 * ফিক্সড অ্যারের চেয়ে ডাইনামিক অ্যারে অর্থাৎ `std::vector` বেশি ব্যবহৃত হয়। 
 * কারণ ভেক্টরের সাইজ রানটাইমে অটোমেটিক বাড়তে বা কমতে পারে।
 * 
 * শেখার বিষয়সমূহ:
 * ১. `std::vector<Object>` কীভাবে তৈরি করতে হয়।
 * ২. `push_back()` বা `emplace_back()` মেথড ব্যবহার করে ভেক্টরে নতুন অবজেক্ট যুক্ত করা।
 * ৩. Range-based for loop (modern C++11 syntax) ব্যবহার করে অবজেক্ট ভেক্টর ট্রাভার্স করা।
 * ৪. ভেক্টরের সাইজ বের করা এবং সাইজ ডাইনামিকালি বাড়ানো।
 */