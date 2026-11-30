#include <iostream>
#include <string>

using namespace std;

class LifecycleDemo {
private:
    string objName;

public:
    LifecycleDemo(string name) {
        objName = name;
        cout << "[Constructor] Object '" << objName << "' is created." << endl;
    }

    ~LifecycleDemo() {
        cout << "[Destructor] Object '" << objName << "' is destroyed." << endl;
    }
};

// গ্লোবাল অবজেক্ট (Global Object)
LifecycleDemo globalObj("Global_Object");

void demoFunction() {
    cout << "\n--- Inside demoFunction ---" << endl;
    
    // লোকাল স্ট্যাক অবজেক্ট (Local Stack Object)
    LifecycleDemo stackObj("Stack_Object");

    // স্ট্যাটিক অবজেক্ট (Static Object)
    static LifecycleDemo staticObj("Static_Object");

    cout << "--- Leaving demoFunction ---" << endl;
    // ফাংশন শেষ হওয়ার কারণে Stack_Object ধ্বংস হবে, কিন্তু Static_Object ধ্বংস হবে না।
}

int main() {
    cout << "\n--- Main Function Started ---" << endl;

    // ১. লোকাল অবজেক্ট লাইফসাইকেল টেস্ট
    demoFunction();
    
    cout << "\nCalling demoFunction again..." << endl;
    demoFunction(); // লক্ষ্য করুন: স্ট্যাটিক অবজেক্ট ২য় বার তৈরি হবে না।

    // ২. হিপ অবজেক্ট লাইফসাইকেল টেস্ট (Heap Object via new/delete)
    cout << "\nCreating Heap Object..." << endl;
    LifecycleDemo* heapObj = new LifecycleDemo("Heap_Object");

    cout << "Deleting Heap Object..." << endl;
    delete heapObj; // ডিলিট করলেই কেবল ডেস্ট্রাক্টর কল হবে

    cout << "\n--- Main Function Ending ---" << endl;
    return 0;
}
// মেইন ফাংশন শেষ হওয়ার পর গ্লোবাল এবং স্ট্যাটিক অবজেক্টগুলো ধ্বংস হবে।





























/**
 * Topic: Object Lifecycle (Stack, Heap, Static, and Global Objects)
 * File: 18_Object_Lifecycle.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ অবজেক্ট কখন তৈরি হয় এবং কখন ধ্বংস (Destroy) হয়, তা জানা মেমরি ম্যানেজমেন্টের জন্য অপরিহার্য।
 * এই ফাইলে আমরা দেখব বিভিন্ন স্কোপের অবজেক্টের লাইফসাইকেল কীভাবে চলে।
 * 
 * ১. Stack Object: ফাংশনের ভেতরে তৈরি হয়। ফাংশন শেষ হলে (বা ব্লক শেষ হলে) স্বয়ংক্রিয়ভাবে ধ্বংস হয়। (LIFO - Last In First Out অর্ডারে)।
 * ২. Heap Object: `new` কী-ওয়ার্ড দিয়ে তৈরি হয়। `delete` না করা পর্যন্ত ধ্বংস হয় না (মেমরি লিক হওয়ার ভয় থাকে)।
 * ৩. Static Object: প্রথমবার লাইনে আসার সময় তৈরি হয় এবং পুরো প্রোগ্রাম শেষ হওয়ার সময় ধ্বংস হয়।
 * ৪. Global Object: মেইন ফাংশন শুরু হওয়ার আগেই তৈরি হয় এবং মেইন ফাংশন শেষ হওয়ার পর ধ্বংস হয়।
 */