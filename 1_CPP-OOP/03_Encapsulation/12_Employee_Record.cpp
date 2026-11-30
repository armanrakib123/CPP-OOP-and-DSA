#include <iostream>
#include <string>

using namespace std;

class EmployeeRecord {
private:
    string empId;
    string name;
    double salary;
    int performanceRating; // 1 to 5

public:
    EmployeeRecord(string id, string empName, double startingSalary) {
        empId = id;
        name = empName;
        salary = startingSalary;
        performanceRating = 3; // ডিফল্ট রেটিং Average (3)
    }

    // --- GETTERS ---
    string getName() const { return name; }
    double getSalary() const { return salary; }
    int getRating() const { return performanceRating; }

    // --- SETTER ---
    void updateRating(int newRating) {
        if (newRating >= 1 && newRating <= 5) {
            performanceRating = newRating;
            cout << "Performance rating updated to " << performanceRating << " for " << name << endl;
        } else {
            cout << "[Error] Rating must be between 1 and 5!" << endl;
        }
    }

    // --- BUSINESS LOGIC ---
    void giveRaise() {
        cout << "\nEvaluating raise for " << name << "..." << endl;
        double incrementPercentage = 0.0;

        if (performanceRating == 5) {
            incrementPercentage = 0.20; // 20%
        } else if (performanceRating == 4) {
            incrementPercentage = 0.10; // 10%
        } else if (performanceRating == 3) {
            incrementPercentage = 0.05; // 5%
        } else {
            cout << "No raise approved due to poor performance." << endl;
            return;
        }

        double raiseAmount = salary * incrementPercentage;
        salary += raiseAmount;
        cout << "Raise Approved! " << (incrementPercentage * 100) 
             << "% increment applied. New Salary: $" << salary << endl;
    }
};

int main() {
    EmployeeRecord emp("EMP-001", "Bob The Builder", 40000.0);

    cout << "Employee: " << emp.getName() << " | Initial Salary: $" << emp.getSalary() << endl;

    // ১. ডিফল্ট রেটিং (৩) এ ইনক্রিমেন্ট চেক
    emp.giveRaise(); // ৫% বাড়বে

    // ২. রেটিং আপডেট করে ৫ করা হলো
    cout << "\nUpdating performance after a great project..." << endl;
    emp.updateRating(5);

    // ৩. নতুন রেটিংয়ে ইনক্রিমেন্ট চেক
    emp.giveRaise(); // ২০% বাড়বে

    // ৪. অবৈধ রেটিং সেট করার চেষ্টা
    cout << "\nAttempting to set invalid rating..." << endl;
    emp.updateRating(10); // Error মেসেজ দেবে

    return 0;
}


























/**
 * Topic: Employee Record Encapsulation
 * File: 12_Employee_Record.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা 'Employee Record' ক্লাসের মাধ্যমে দেখব কীভাবে ডেটা হাইডিং এবং এনক্যাপসুলেশন 
 * বিজনেস লজিক মেইনটেইন করতে সাহায্য করে।
 * 
 * রুলস:
 * ১. `salary` এবং `performanceRating` প্রাইভেট থাকবে।
 * ২. বাইরে থেকে কেউ সরাসরি স্যালারি বাড়াতে পারবে না। 
 * ৩. স্যালারি বাড়ানোর জন্য `giveRaise()` মেথড কল করতে হবে, যা ভেতরে পারফরম্যান্স রেটিং চেক করে 
 *    নিজস্ব লজিক অনুযায়ী (যেমন- রেটিং ৫ হলে ২০% ইনক্রিমেন্ট, রেটিং ৪ হলে ১০%) স্যালারি আপডেট করবে।
 */