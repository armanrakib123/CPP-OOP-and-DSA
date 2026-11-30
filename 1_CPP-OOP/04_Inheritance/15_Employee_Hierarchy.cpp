#include <iostream>
#include <string>

using namespace std;

// লেভেল ১: Base Class
class Employee {
protected:
    string name;
    int id;
    double baseSalary;

public:
    Employee(string n, int i, double sal) : name(n), id(i), baseSalary(sal) {}

    void displayProfile() {
        cout << "ID: " << id << " | Name: " << name << " | Base: $" << baseSalary << endl;
    }
};

// লেভেল ২: Full Time Employee (Employee কে ইনহেরিট করছে)
class FullTimeEmployee : public Employee {
private:
    double bonus;

public:
    FullTimeEmployee(string n, int i, double sal, double b) 
        : Employee(n, i, sal), bonus(b) {}

    void calculateSalary() {
        cout << "[Full-Time] Total Salary (Salary + Bonus): $" << (baseSalary + bonus) << endl;
    }
};

// লেভেল ২: Part Time Employee (Employee কে ইনহেরিট করছে)
class PartTimeEmployee : public Employee {
protected:
    double hourlyRate;
    int hoursWorked;

public:
    PartTimeEmployee(string n, int i, double rate, int hours) 
        : Employee(n, i, 0.0), hourlyRate(rate), hoursWorked(hours) {} // পার্ট-টাইমারদের বেইজ স্যালারি ০

    void calculateSalary() {
        cout << "[Part-Time] Total Salary (Rate * Hours): $" << (hourlyRate * hoursWorked) << endl;
    }
};

// লেভেল ৩: Intern (PartTimeEmployee কে ইনহেরিট করছে)
class Intern : public PartTimeEmployee {
private:
    string universityName;

public:
    Intern(string n, int i, double rate, int hours, string uni) 
        : PartTimeEmployee(n, i, rate, hours), universityName(uni) {}

    void displayInternDetails() {
        cout << "Intern from: " << universityName << endl;
    }
};

int main() {
    cout << "--- Employee Hierarchy Simulation ---" << endl;

    // ফুল-টাইম এমপ্লয়ি
    cout << "\nCreating Full-Time Employee..." << endl;
    FullTimeEmployee ft("Sajid", 201, 5000.0, 1200.0);
    ft.displayProfile();
    ft.calculateSalary();

    // পার্ট-টাইম এমপ্লয়ি
    cout << "\nCreating Part-Time Employee..." << endl;
    PartTimeEmployee pt("Riya", 202, 25.0, 80);
    pt.displayProfile();
    pt.calculateSalary();

    // ইন্টার্ন
    cout << "\nCreating Intern..." << endl;
    Intern intern("Tanvir", 203, 15.0, 40, "BUET");
    intern.displayProfile();
    intern.displayInternDetails();
    intern.calculateSalary();

    return 0;
}





























/**
 * Topic: Employee Hierarchy (Domain Modeling)
 * File: 15_Employee_Hierarchy.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * কর্পোরেট বা অফিস অ্যাপ্লিকেশনগুলোতে 'Employee Hierarchy' একটি অত্যন্ত সাধারণ এবং দরকারি মডেল।
 * 
 * জেনারেশন লেভেল:
 *              [ Employee ] (Base)
 *             /            \
 *      [ FullTimeEmployee ] [ PartTimeEmployee ] (Hierarchical)
 *                                  |
 *                              [ Intern ] (Specialization)
 */