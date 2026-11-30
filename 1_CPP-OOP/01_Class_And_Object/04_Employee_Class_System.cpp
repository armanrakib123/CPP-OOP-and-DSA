#include <iostream>
#include <string>

using namespace std;

class Employee {
public:
    int id;
    string name;
    string department;
    double monthlySalary;

    double getAnnualSalary() {
        return monthlySalary * 12;
    }

    void raiseSalary(double percentage) {
        if (percentage > 0) {
            monthlySalary += (monthlySalary * (percentage / 100.0));
            cout << "Salary raised by " << percentage << "successfully!" << endl;
        } else {
            cout << "Invalid raise percentage!" << endl;
        }
    }

    double calculateTax() {
        return getAnnualSalary() * 0.15;
    }

    void displayEmployeeInfo() {
        cout << "============= EMPLOYEE DETAILS =============" << endl;
        cout << "ID            : " << id << endl;
        cout << "Name          : " << name << endl;
        cout << "Department    : " << department << endl;
        cout << "Monthly Salary: $" << monthlySalary << endl;
        cout << "Annual Salary : $" << getAnnualSalary() << endl;
        cout << "Annual Tax(15%): $" << calculateTax() << endl;
        cout << "Net Take-Home : $" << (getAnnualSalary() - calculateTax()) << endl;
        cout << "============================================" << endl;
    }
};

int main() {
    Employee emp1;
    emp1.id = 1001;
    emp1.name = "Tahsin Alom";
    emp1.department = "Software Engineering";
    emp1.monthlySalary = 7500.00;

    cout << "Initial Employee State:" << endl;
    emp1.displayEmployeeInfo();

    cout << "\nApplying 10% salary raise..." << endl;
    emp1.raiseSalary(10.0);

    cout << "\nUpdated Employee State:" << endl;
    emp1.displayEmployeeInfo();

    return 0;
}


















/**
 * Topic: Employee Class System
 * File: 04_Employee_Class_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি Employee বা কর্মকর্তা ম্যানেজমেন্ট সিস্টেম দেখব।
 * এখানে আমরা শিখব কীভাবে অবজেক্টের ডেটা ম্যানিপুলেট করতে হয় এবং সেলারি হাইকের (Salary Raise) মতো বাস্তব হিসাব কষতে হয়।
 * 
 * শেখার বিষয়সমূহ:
 * ১. বেসিক ডেটার উপর ভিত্তি করে অ্যাডভান্সড ক্যালকুলেশন (যেমন- বাৎসরিক ট্যাক্স কাটা)।
 * ২. মেম্বার ফাংশনের মাধ্যমে অবজেক্টের অভ্যন্তরীণ ভ্যালু আপডেট বা পরিবর্তন করা (যেমন- বেতন বৃদ্ধি করা)।
 */