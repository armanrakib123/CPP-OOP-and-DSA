#include <iostream>
#include <string>

using namespace std;

// Base Class (প্যারেন্ট ক্লাস)
class Parent {
protected:
    string role;

public:
    Parent() {
        role = "Parent";
    }

    void showMessage() {
        cout << "[Parent Class] This is a message from the parent class." << endl;
    }
};

// Derived Class (চাইল্ড ক্লাস)
class Child : public Parent {
private:
    string role; // এটি প্যারেন্টের 'role' ভ্যারিয়েবলকে হাইড করছে (Name Hiding)

public:
    Child() {
        role = "Child";
    }

    // মেথড ওভাররাইডিং (Method Overriding)
    void showMessage() {
        cout << "[Child Class] This is a message from the child class." << endl;
    }

    void display() {
        // ১. নিজের মেম্বার এবং মেথড কল করা
        cout << "My role: " << role << endl; // প্রিন্ট করবে "Child"
        showMessage();                      // কল করবে Child-এর showMessage()

        cout << "\n--- Accessing Parent (Super Class) members ---" << endl;

        // ২. C++ এ 'super' এর অল্টারনেটিভ হিসেবে Parent:: ব্যবহার করা
        // প্যারেন্ট ক্লাসের ভ্যারিয়েবল এক্সেস করা
        cout << "Parent's role: " << Parent::role << endl; // প্রিন্ট করবে "Parent"

        // প্যারেন্ট ক্লাসের মেথড কল করা
        Parent::showMessage(); // কল করবে Parent-এর showMessage()
    }
};

int main() {
    cout << "--- C++ Super Keyword Equivalent Example ---" << endl;
    
    Child obj;
    obj.display();

    return 0;
}






















/**
 * Topic: C++ equivalent of "super" keyword (Scope Resolution)
 * File: 09_Super_Keyword_Equivalent.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Java বা Python-এর মতো ল্যাঙ্গুয়েজে `super` কি-ওয়ার্ড ব্যবহার করে চাইল্ড ক্লাস থেকে প্যারেন্ট ক্লাসের 
 * মেথড বা ভ্যারিয়েবল এক্সেস করা যায়। কিন্তু C++ এ কোনো বিল্ট-ইন `super` কি-ওয়ার্ড নেই।
 * 
 * C++ এ Super-এর অল্টারনেটিভ (Alternative):
 * - C++ এ আমরা Scope Resolution Operator (`::`) ব্যবহার করে নির্দিষ্ট প্যারেন্ট ক্লাসের নাম উল্লেখ করে 
 *   তার মেম্বার বা মেথড এক্সেস করি। 
 *   যেমন: `ParentClassName::methodName()`
 * 
 * কেন এটি দরকার?
 * - যখন চাইল্ড ক্লাসে কোনো মেথড Override করা হয় (অর্থাৎ প্যারেন্ট ও চাইল্ড ক্লাসে একই নামের মেথড থাকে), 
 *   তখন চাইল্ড ক্লাস থেকে প্যারেন্টের অরিজিনাল মেথডটিকে ডাকতে এই স্কোপ রেজোলিউশন ব্যবহার করা অত্যন্ত জরুরী।
 */