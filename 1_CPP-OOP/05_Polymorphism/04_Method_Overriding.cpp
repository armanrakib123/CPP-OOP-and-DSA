#include <iostream>
using namespace std;

// Base Class
class Parent {
public:
    // কোনো 'virtual' কি-ওয়ার্ড নেই
    void show() {
        cout << "[Parent show] Executed Parent's logic." << endl;
    }
};

// Derived Class
class Child : public Parent {
public:
    // মেথড ওভাররাইড করছি
    void show() {
        cout << "[Child show] Executed Child's logic." << endl;
    }
};

int main() {
    cout << "--- Method Overriding & Early Binding ---" << endl;

    Parent pObj;
    Child cObj;

    // ১. স্বাভাবিক অবজেক্ট কল (সঠিক আচরণ দেখাবে)
    cout << "Direct Call:" << endl;
    pObj.show(); // Parent show
    cObj.show(); // Child show

    cout << "\nPointer Calls (Static Binding):" << endl;
    // ২. প্যারেন্ট টাইপের পয়েন্টার দিয়ে চাইল্ডের অবজেক্ট নির্দেশ করা
    Parent* ptr = &cObj;

    // যেহেতু `show` মেথডটি ভার্চুয়াল নয়, তাই কম্পাইল-টাইমেই ডিসিশন হয়ে যায় (Early Binding)।
    // পয়েন্টারটি যেহেতু Parent ক্লাসের, তাই চাইল্ড অবজেক্ট থাকা সত্ত্বেও প্যারেন্ট ক্লাসের মেথড রান হবে!
    ptr->show(); // Output: [Parent show]

    return 0;
}
























/**
 * Topic: Method Overriding & Static Binding
 * File: 04_Method_Overriding.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Method Overriding (মেথড ওভাররাইডিং) হলো রান-টাইম পলিমরফিজমের ভিত্তি।
 * 
 * সংজ্ঞা:
 * - যখন বেস ক্লাস এবং ডিরাইভড (চাইল্ড) ক্লাসে একই নামের, একই রিটার্ন টাইপের এবং একই প্যারামিটার লিস্টের 
 *   মেথড থাকে, তখন তাকে Method Overriding বলে।
 * - ওভাররাইড করা চাইল্ড ক্লাসের মেথডটি প্যারেন্ট ক্লাসের মেথডকে হাইড বা প্রতিস্থাপন করে।
 * 
 * গুরুত্বপূর্ণ বিষয় (Static Binding / Early Binding):
 * - যদি আমরা মেথডের আগে `virtual` কি-ওয়ার্ড ব্যবহার না করি, তবে C++ এ Static Binding ঘটে। 
 * - এর ফলে, আমরা যদি কোনো প্যারেন্ট ক্লাসের পয়েন্টার (Base Pointer) দিয়ে চাইল্ডের অবজেক্ট নির্দেশ করি, 
 *   তা সত্ত্বেও পয়েন্টারের টাইপ প্যারেন্ট হওয়ায় প্যারেন্ট ক্লাসের মেথডটিই রান হবে!
 * - এই ফাইলটিতে আমরা মেথড ওভাররাইডিং এর প্রাথমিক আচরণ ও স্ট্যাটিক বাইন্ডিং এর সমস্যাটি দেখব।
 */