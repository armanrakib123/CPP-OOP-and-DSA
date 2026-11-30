#include <iostream>
#include <string>

using namespace std;

class Employee {
private:
    string employeeName;
    double salary;

public:
    Employee(string name, double initialSalary) {
        employeeName = name;
        salary = initialSalary;
    }

    // --- GETTERS ---
    // প্রাইভেট ডেটা পড়ার জন্য পাবলিক গেটার মেথড
    string getName() {
        return employeeName;
    }

    double getSalary() {
        return salary;
    }

    // --- SETTERS ---
    // প্রাইভেট ডেটা পরিবর্তন করার জন্য পাবলিক সেটার মেথড
    void setName(string newName) {
        employeeName = newName;
    }

    void setSalary(double newSalary) {
        salary = newSalary;
    }
};

int main() {
    // ১. অবজেক্ট তৈরি
    Employee emp1("John Doe", 50000.0);

    // ২. Getter ব্যবহার করে মান পড়া
    cout << "Original Name  : " << emp1.getName() << endl;
    cout << "Original Salary: $" << emp1.getSalary() << endl;

    // ৩. Setter ব্যবহার করে মান পরিবর্তন করা
    cout << "\nUpdating employee details via setters..." << endl;
    emp1.setName("John Smith");
    emp1.setSalary(65000.0);

    // ৪. আপডেট হওয়ার পর আবার Getter দিয়ে মান পড়া
    cout << "Updated Name   : " << emp1.getName() << endl;
    cout << "Updated Salary : $" << emp1.getSalary() << endl;

    return 0;
}
























/**
 * Topic: Getter and Setter
 * File: 02_Getter_And_Setter.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যখন আমরা ক্লাসের ডেটা মেম্বারগুলোকে `private` করি, তখন বাইরের কোড সরাসরি সেগুলো পড়তে বা লিখতে পারে না।
 * কিন্তু অনেক সময় আমাদের ওই ডেটাগুলো পড়া বা আপডেট করার প্রয়োজন হয়। এর জন্য আমরা 'Getter' এবং 'Setter' মেথড ব্যবহার করি।
 * 
 * ১. Getter (অ্যাক্সেসর/Accessor):
 *    - এটি একটি `public` ফাংশন যা প্রাইভেট ভ্যারিয়েবলের ভ্যালু রিটার্ন করে (যাতে বাইরে থেকে পড়া যায়)।
 *    - সাধারণত এর নাম `get<VariableName>` দেওয়া হয়।
 * 
 * ২. Setter (মিউটেটর/Mutator):
 *    - এটি একটি `public` ফাংশন যা বাইরের ভ্যালু নিয়ে এসে প্রাইভেট ভ্যারিয়েবলে সেট বা আপডেট করে।
 *    - সাধারণত এর নাম `set<VariableName>` দেওয়া হয়।
 * 
 * সুবিধা: Getter/Setter ব্যবহার করলে আমরা ডেটার ওপর পূর্ণ নিয়ন্ত্রণ রাখতে পারি। 
 * কেউ চাইলে সরাসরি ভ্যালু চেঞ্জ করতে পারবে না, তাকে Setter এর মাধ্যমেই আসতে হবে।
 */