#include <iostream>
#include <string>

using namespace std;

class Base {
public:
    int publicVar;       
protected:
    int protectedVar;    
private:
    int privateVar;      

public:
    Base() {
        publicVar = 10;
        protectedVar = 20;
        privateVar = 30;
    }
};

// Protected Inheritance
class Derived : protected Base {
public:
    void showData() {
        cout << "[Derived Class Methods]" << endl;
        
        // ১. Public মেম্বারটি Protected হয়ে ইনহেরিট হয়েছে, তাই ক্লাসের ভেতর থেকে এক্সেস করা যাবে।
        cout << "Public Var (now Protected): " << publicVar << endl;
        
        // ২. Protected মেম্বারটি Protected-ই আছে, ক্লাসের ভেতর থেকে এক্সেস করা যাবে।
        cout << "Protected Var (remains Protected): " << protectedVar << endl;
        
        // ৩. Private মেম্বার এক্সেস করা যাবে না।
        // cout << "Private Var: " << privateVar << endl; // Error!
    }
};

int main() {
    cout << "--- Protected Inheritance Rules ---" << endl;
    Derived obj;

    // ক্লাসের ভেতর থেকে ডেটা দেখছি
    obj.showData();

    cout << "\n[Main Function (Outside Class)]" << endl;
    
    // ১. Public Inheritance হলে আমরা `obj.publicVar` প্রিন্ট করতে পারতাম।
    // কিন্তু Protected Inheritance এ publicVar টি protected হয়ে গেছে!
    // তাই নিচের কোডটি এখন কম্পাইলার এরর দেবে:
    
    // cout << "Accessing publicVar from main: " << obj.publicVar << endl; // ERROR!

    cout << "Cannot access 'publicVar' directly from main() because it became 'protected' during inheritance." << endl;

    return 0;
}






















/**
 * Topic: Protected Inheritance (Access Specifiers)
 * File: 05_Protected_Inheritance.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Protected Inheritance এর রুলস: `class Child : protected Parent`
 * ১. Parent এর Public মেম্বার -> Child এ এসে Protected হয়ে যায়! 
 *    (অর্থাৎ, পাবলিক প্রপার্টিগুলো বাইরে থেকে আর এক্সেস করা যাবে না, শুধু চাইল্ড ক্লাসের ভেতরে ব্যবহার করা যাবে)।
 * ২. Parent এর Protected মেম্বার -> Child এ Protected-ই থাকে।
 * ৩. Parent এর Private মেম্বার -> বরাবরের মতোই ইনহেরিট হয় না।
 * 
 * এটি খুব রেয়ারলি ব্যবহার করা হয়। যখন আমরা চাই Parent এর কোনো বৈশিষ্ট্যই যেন Child এর অবজেক্ট 
 * দিয়ে সরাসরি বাইরের কেউ (যেমন main ফাংশনে) এক্সেস করতে না পারে, তখন এটি ব্যবহার করা হয়।
 */