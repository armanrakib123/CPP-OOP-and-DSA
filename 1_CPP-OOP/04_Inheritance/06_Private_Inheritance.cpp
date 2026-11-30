#include <iostream>
#include <string>

using namespace std;

class Base {
public:
    int publicVar;       
protected:
    int protectedVar;    

public:
    Base() {
        publicVar = 100;
        protectedVar = 200;
    }
};

// Private Inheritance
class Derived : private Base {
public:
    void showData() {
        cout << "[Derived Class Methods]" << endl;
        
        // ১. Public মেম্বারটি Private হয়ে ইনহেরিট হয়েছে, তাই শুধু এই ক্লাসের ভেতরে এক্সেস করা যাবে।
        cout << "Public Var (now Private): " << publicVar << endl;
        
        // ২. Protected মেম্বারটিও Private হয়ে ইনহেরিট হয়েছে, তাই এই ক্লাসের ভেতরে এক্সেস করা যাবে।
        cout << "Protected Var (now Private): " << protectedVar << endl;
    }
};

// গ্র্যান্ডচাইল্ড ক্লাস (Grandchild)
class SubDerived : public Derived {
public:
    void tryAccess() {
        // cout << publicVar; // ERROR! publicVar এখন Derived ক্লাসের Private প্রপার্টি, তাই এখানে পাওয়া যাবে না!
        cout << "SubDerived cannot access anything from Base because Derived used private inheritance." << endl;
    }
};

int main() {
    cout << "--- Private Inheritance Rules ---" << endl;
    Derived obj;

    // ক্লাসের ভেতর থেকে ডেটা দেখছি
    obj.showData();

    cout << "\n[Main Function (Outside Class)]" << endl;
    
    // cout << obj.publicVar << endl; // ERROR! publicVar এখন প্রাইভেট!

    cout << "Cannot access 'publicVar' directly from main() because it became 'private' during inheritance." << endl;

    return 0;
}


























/**
 * Topic: Private Inheritance (Access Specifiers)
 * File: 06_Private_Inheritance.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Private Inheritance এর রুলস: `class Child : private Parent`
 * ১. Parent এর Public মেম্বার -> Child এ এসে Private হয়ে যায়! 
 * ২. Parent এর Protected মেম্বার -> Child এ এসে Private হয়ে যায়!
 * ৩. Parent এর Private মেম্বার -> ইনহেরিট হয় না।
 * 
 * কেন এটি ব্যবহার করা হয়?
 * - যখন আমরা চাই যে, Parent এর কোনো বৈশিষ্ট্যই Child এর বাইরে (main ফাংশনে) এক্সেস করা যাবে না, 
 *   এমনকি Child এরও যদি কোনো সাব-চাইল্ড (Grandchild) থাকে, সেও যেন এক্সেস করতে না পারে! 
 * - অর্থাৎ ইনহেরিটেন্সের চেইন এখানেই (Child এ) শেষ করে দিতে চাইলে Private Inheritance ব্যবহার করা হয়।
 */