#include <iostream>
#include <string>

using namespace std;

class Base {
public:
    int publicVar;       // যে কেউ এক্সেস করতে পারবে
protected:
    int protectedVar;    // শুধু Base এবং এর Child ক্লাসগুলো এক্সেস করতে পারবে
private:
    int privateVar;      // শুধু Base ক্লাস এক্সেস করতে পারবে, Child-ও পারবে না!

public:
    Base() {
        publicVar = 1;
        protectedVar = 2;
        privateVar = 3;
    }
};

// Public Inheritance
class Derived : public Base {
public:
    void showData() {
        cout << "[Derived Class Methods]" << endl;
        
        // ১. Public মেম্বার এক্সেস করা (বৈধ)
        cout << "Public Var: " << publicVar << endl;
        
        // ২. Protected মেম্বার এক্সেস করা (বৈধ, কারণ আমরা চাইল্ড ক্লাসের ভেতরে আছি)
        cout << "Protected Var: " << protectedVar << endl;
        
        // ৩. Private মেম্বার এক্সেস করার চেষ্টা (অবৈধ)
        // cout << "Private Var: " << privateVar << endl; // Error!
    }
};

int main() {
    cout << "--- Public Inheritance Rules ---" << endl;
    Derived obj;

    // চাইল্ড ক্লাসের ভেতর থেকে ডেটা দেখছি
    obj.showData();

    cout << "\n[Main Function (Outside Class)]" << endl;
    
    // ১. পাবলিক ভ্যারিয়েবল সরাসরি এক্সেস করা (বৈধ)
    cout << "Accessing publicVar from main: " << obj.publicVar << endl;

    // ২. প্রটেক্টেড ভ্যারিয়েবল সরাসরি এক্সেস করার চেষ্টা (অবৈধ, কারণ main ফাংশন ক্লাসের বাইরে)
    // cout << obj.protectedVar << endl; // Error!

    return 0;
}


























/**
 * Topic: Public Inheritance (Access Specifiers)
 * File: 04_Public_Inheritance.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ইনহেরিটেন্সের সময় আমরা যে Access Specifier (public, protected, private) ব্যবহার করি, 
 * তার ওপর নির্ভর করে প্যারেন্ট ক্লাসের মেম্বারগুলো চাইল্ড ক্লাসে কীভাবে ইনহেরিট হবে তা ঠিক হয়।
 * 
 * Public Inheritance এর রুলস: `class Child : public Parent`
 * ১. Parent এর Public মেম্বার -> Child এ Public হয়ে আসে (অর্থাৎ বাইরে থেকেও এক্সেস করা যায়)।
 * ২. Parent এর Protected মেম্বার -> Child এ Protected হয়ে আসে (অর্থাৎ শুধু Child এর ভেতরে এক্সেস করা যায়, বাইরে থেকে নয়)।
 * ৩. Parent এর Private মেম্বার -> Child এ কখনোই ইনহেরিট হয় না (অ্যাক্সেসযোগ্য নয়)।
 * 
 * সাধারণত C++ এ ৯৯% ক্ষেত্রে Public Inheritance ব্যবহার করা হয়।
 */