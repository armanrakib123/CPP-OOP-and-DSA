#include <iostream>

using namespace std;

class BaseWithoutVirtual {
public:
    BaseWithoutVirtual() { cout << "BaseWithoutVirtual Constructor" << endl; }
    
    // নন-ভার্চুয়াল ডেসট্রাক্টর (ঝুঁকিপূর্ণ)
    ~BaseWithoutVirtual() { cout << "BaseWithoutVirtual Destructor (No Virtual)" << endl; }
};

class DerivedWithoutVirtual : public BaseWithoutVirtual {
private:
    int* data;
public:
    DerivedWithoutVirtual() {
        data = new int[100]; // ডাইনামিক অ্যারে মেমরি এলোকেশন
        cout << "DerivedWithoutVirtual Constructor" << endl;
    }
    ~DerivedWithoutVirtual() {
        delete[] data; // মেমরি ক্লিয়ার করা হচ্ছে
        cout << "DerivedWithoutVirtual Destructor (Dynamic memory cleared!)" << endl;
    }
};

class BaseWithVirtual {
public:
    BaseWithVirtual() { cout << "BaseWithVirtual Constructor" << endl; }
    
    // ভার্চুয়াল ডেসট্রাক্টর (নিরাপদ)
    virtual ~BaseWithVirtual() { cout << "BaseWithVirtual Destructor (Virtual)" << endl; }
};

class DerivedWithVirtual : public BaseWithVirtual {
private:
    int* data;
public:
    DerivedWithVirtual() {
        data = new int[100];
        cout << "DerivedWithVirtual Constructor" << endl;
    }
    ~DerivedWithVirtual() {
        delete[] data;
        cout << "DerivedWithVirtual Destructor (Dynamic memory cleared!)" << endl;
    }
};

int main() {
    // ১. ভার্চুয়াল ডেসট্রাক্টর ছাড়া ডিলিট করার চেষ্টা (লিক ঘটবে)
    cout << "--- 1. Deleting without Virtual Destructor ---" << endl;
    BaseWithoutVirtual* badPtr = new DerivedWithoutVirtual();
    delete badPtr; // লক্ষ্য করুন: Derived ক্লাসের ডেসট্রাক্টর কলই হবে না!

    cout << "\n---------------------------------------------\n" << endl;

    // ২. ভার্চুয়াল ডেসট্রাক্টর সহ ডিলিট করা (নিরাপদ)
    cout << "--- 2. Deleting with Virtual Destructor ---" << endl;
    BaseWithVirtual* goodPtr = new DerivedWithVirtual();
    delete goodPtr; // এখানে প্রথমে Derived এবং পরে Base ডেসট্রাক্টর রান হবে

    return 0;
}

























/**
 * Topic: Virtual Destructors & Memory Leak Prevention
 * File: 11_Virtual_Destructor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি C++ ইন্টারভিউয়ের অন্যতম একটি ফেভারিট এবং গুরুত্বপূর্ণ প্রশ্ন।
 * 
 * সমস্যা:
 * - যখন আমরা একটি Base Class Pointer দিয়ে চাইল্ড ক্লাসের অবজেক্ট তৈরি করি (যেমন: `Base* ptr = new Derived()`), 
 *   এবং কাজ শেষে যখন `delete ptr` কল করি, তখন যদি Base ক্লাসের Destructor টি `virtual` না হয়, 
 *   তবে শুধুমাত্র Base ক্লাসের Destructor কল হয়! 
 * - চাইল্ড ক্লাসের Destructor রান হয় না, ফলে চাইল্ড ক্লাসের মেমোরি বা রিসোর্সগুলো লিক (Memory Leak) হয়।
 * 
 * সমাধান:
 * - Base ক্লাসের Destructor এর আগে `virtual` কি-ওয়ার্ড যোগ করতে হবে। 
 * - এর ফলে ডিলিট করার সময় রান-টাইম ডিসপ্যাচ হবে এবং সঠিক সিকোয়েন্সে প্রথমে Derived ক্লাসের ডেসট্রাক্টর 
 *   এবং তারপর Base ক্লাসের ডেসট্রাক্টর কল হবে।
 */