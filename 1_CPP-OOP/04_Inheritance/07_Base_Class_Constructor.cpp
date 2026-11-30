#include <iostream>
#include <string>

using namespace std;

// প্যারেন্ট ক্লাস
class Base {
public:
    Base() {
        cout << "1. Base Class Constructor Called!" << endl;
    }
};

// চাইল্ড ক্লাস
class Derived : public Base {
public:
    Derived() {
        cout << "2. Derived Class Constructor Called!" << endl;
    }
};

// গ্র্যান্ডচাইল্ড ক্লাস
class SubDerived : public Derived {
public:
    SubDerived() {
        cout << "3. SubDerived Class Constructor Called!" << endl;
    }
};

int main() {
    cout << "--- Constructor Execution Order ---" << endl;
    
    // আমরা শুধু SubDerived (নাতি) ক্লাসের অবজেক্ট তৈরি করছি
    cout << "Creating object of SubDerived..." << endl;
    
    SubDerived obj; 
    
    // আউটপুট হবে:
    // 1. Base Class Constructor Called!
    // 2. Derived Class Constructor Called!
    // 3. SubDerived Class Constructor Called!

    cout << "\nNotice how the Base class is always built first." << endl;

    return 0;
}



























/**
 * Topic: Base Class Constructor in Inheritance
 * File: 07_Base_Class_Constructor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ইনহেরিটেন্সের ক্ষেত্রে যখন আমরা কোনো চাইল্ড ক্লাসের (Derived Class) অবজেক্ট তৈরি করি, 
 * তখন মেমোরিতে অবজেক্ট তৈরির একটি নির্দিষ্ট সিরিয়াল বা ক্রম (Order) আছে।
 * 
 * রুল: 
 * - কনস্ট্রাক্টর সবসময় "Base to Derived" (প্যারেন্ট থেকে চাইল্ড) অর্ডারে কল হয়।
 * - অর্থাৎ, আগে Parent ক্লাসের কনস্ট্রাক্টর কল হবে, এরপর Child ক্লাসের কনস্ট্রাক্টর কল হবে।
 * 
 * কেন? কারণ চাইল্ড ক্লাস প্যারেন্টের ওপর নির্ভরশীল। প্যারেন্টের ডেটা ঠিকমতো ইনিশিয়ালাইজ 
 * না হওয়া পর্যন্ত চাইল্ডের অস্তিত্ব পূর্ণ হয় না।
 */