#include <iostream>
using namespace std;

// ১. কোনো ভার্চুয়াল মেথড ছাড়া ক্লাস
class EmptyClass {
    // কোনো ভ্যারিয়েবল বা ভার্চুয়াল মেথড নেই
};

class NonVirtualClass {
    int x; // ৪ বাইট
public:
    void display() {} // নন-ভার্চুয়াল মেথড সাইজে কোনো প্রভাব ফেলে না
};

// ২. ভার্চুয়াল মেথড সহ ক্লাস
class VirtualClass {
    int x; // ৪ বাইট
public:
    virtual void display() {} // ভার্চুয়াল মেথড থাকার জন্য কম্পাইলার _vptr যোগ করবে (৮ বাইট)
};

int main() {
    cout << "--- Size of Classes Under the Hood (64-bit system) ---" << endl;

    // খালি ক্লাসের সাইজ ১ বাইট হয় (মেমোরিতে এড্রেস নিশ্চিত করার জন্য)
    cout << "Size of EmptyClass: " << sizeof(EmptyClass) << " byte" << endl;

    // ৪ বাইট (শুধু int x)
    cout << "Size of NonVirtualClass: " << sizeof(NonVirtualClass) << " bytes" << endl;

    // ১২ বাইট হওয়া উচিত (৪ বাইট int x + ৮ বাইট _vptr) কিন্তু প্যাডিংয়ের কারণে ১৬ বাইট দেখাবে (Alignment Rule)
    cout << "Size of VirtualClass: " << sizeof(VirtualClass) << " bytes" << endl;

    cout << "\nNotice how adding a single 'virtual' function expands the memory footprint of the class due to the addition of _vptr." << endl;

    return 0;
}




























/**
 * Topic: Dynamic Dispatch, VTable, and VPTR Under the Hood
 * File: 12_Dynamic_Dispatch.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ ভার্চুয়াল ফাংশনের মাধ্যমে রান-টাইম পলিমরফিজম কিভাবে কাজ করে তা ইন্টারনালি বোঝার জন্য 
 * VTable (Virtual Table) এবং VPTR (Virtual Pointer) জানা জরুরি।
 * 
 * ১. VPTR (Virtual Pointer):
 *    - যখন কোনো ক্লাসে অন্তত একটি ভার্চুয়াল মেথড থাকে, কম্পাইলার ঐ ক্লাসের অবজেক্টের মধ্যে গোপনে 
 *      একটি পয়েন্টার যোগ করে দেয়, যার নাম `_vptr`।
 *    - এই পয়েন্টারটি ক্লাসের VTable-কে পয়েন্ট করে। 
 *    - এর কারণে ক্লাসের সাইজ ৮ বাইট (৬4-bit সিস্টেমে) বেড়ে যায়।
 * 
 * ২. VTable (Virtual Table):
 *    - এটি কম্পাইলারের তৈরি একটি স্ট্যাটিক টেবিল যা ক্লাসের সমস্ত ভার্চুয়াল মেথডগুলোর এড্রেস ধারণ করে।
 * 
 * ৩. Dynamic Dispatch:
 *    - রান-টাইমে যখন আমরা `basePtr->virtualMethod()` কল করি, তখন ওএস সরাসরি ফাংশন কল না করে:
 *      অবজেক্ট -> _vptr -> VTable -> Function Address খুঁজে নিয়ে কল করে। এই প্রসেসটিকে Dynamic Dispatch বলে।
 */