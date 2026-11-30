#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ১. Abstract Base Class
class Employee {
protected:
    string name;
    int id;

public:
    Employee(string empName, int empId) : name(empName), id(empId) {}

    // পিওর ভার্চুয়াল মেথড
    virtual double calculatePay() const = 0;

    virtual void displayInfo() const {
        cout << "ID: " << id << " | Name: " << name << " | Earned: $" << calculatePay() << endl;
    }

    virtual ~Employee() {}
};

// ২. Salaried Employee (মাসিক/সাপ্তাহিক নির্দিষ্ট বেতনের এমপ্লয়ি)
class SalariedEmployee : public Employee {
private:
    double weeklySalary;

public:
    SalariedEmployee(string empName, int empId, double salary) 
        : Employee(empName, empId), weeklySalary(salary) {}

    double calculatePay() const override {
        return weeklySalary;
    }
};

// ৩. Hourly Employee (ঘণ্টা চুক্তিতে কাজ করা এমপ্লয়ি)
class HourlyEmployee : public Employee {
private:
    double hourlyRate;
    double hoursWorked;

public:
    HourlyEmployee(string empName, int empId, double rate, double hours) 
        : Employee(empName, empId), hourlyRate(rate), hoursWorked(hours) {}

    double calculatePay() const override {
        // ওভারটাইম লজিক (৪০ ঘণ্টার বেশি কাজ করলে ১.৫ গুণ রেট)
        if (hoursWorked <= 40) {
            return hourlyRate * hoursWorked;
        } else {
            double regularPay = hourlyRate * 40;
            double overtimePay = (hoursWorked - 40) * hourlyRate * 1.5;
            return regularPay + overtimePay;
        }
    }
};

int main() {
    cout << "--- Corporate Payroll Processing ---" << endl;

    // এমপ্লয়িদের অবজেক্ট তৈরি
    SalariedEmployee emp1("Sabbir", 101, 1500.00); // ফিক্সড $১৫০০/সপ্তাহ
    HourlyEmployee emp2("Rashed", 102, 25.0, 45); // ২৫ ডলার প্রতি ঘণ্টা, ৪৫ ঘণ্টা কাজ (৫ ঘণ্টা ওভারটাইম)

    // পলিমরফিক লিস্টে এমপ্লয়িদের রাখা
    vector<Employee*> staff = {&emp1, &emp2};

    double totalPayroll = 0;

    cout << "\nProcessing Salaries:" << endl;
    for (const Employee* emp : staff) {
        emp->displayInfo(); // Dynamic Dispatch!
        totalPayroll += emp->calculatePay();
    }

    cout << "\nTotal Payroll Cost for this week: $" << totalPayroll << endl;

    return 0;
}



























/**
 * Topic: Employee Salary & Payroll System (Polymorphism)
 * File: 16_Employee_Salary_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো করপোরেট ব্যাকএন্ড সিস্টেমে স্যালারি প্রসেস করার জন্য পেমেন্ট মডুলারাইজ করতে পলিমরফিজম ব্যবহার করা হয়।
 * 
 * জেনারেশন লেভেল:
 *              [ Employee ] (Abstract Base)
 *             /            \
 *      [ SalariedEmployee ] [ HourlyEmployee ]
 * 
 * রুলস:
 * ১. `Employee` ক্লাসে একটি পিওর ভার্চুয়াল মেথড `calculatePay()` থাকবে।
 * ২. `SalariedEmployee` এ প্রতি সপ্তাহের ফিক্সড স্যালারি থাকবে।
 * ৩. `HourlyEmployee` এ ঘণ্টায় কাজের রেট ও টোটাল কাজের ঘণ্টার ওপর ভিত্তি করে স্যালারি বের করা হবে।
 * ৪. `Payroll` ক্লাসে সমস্ত এমপ্লয়িদের বেতন একসাথে ক্যালকুলেট করার পলিমরফিক লুপ থাকবে।
 */