#include <iostream>
#include <string>

using namespace std;

class Device {
private:
    string name;

public:
    Device(string deviceName) {
        name = deviceName;
        cout << "[Constructor] Device '" << name << "' is turned ON." << endl;
    }

    // ডেস্ট্রাক্টর
    ~Device() {
        cout << "[Destructor] Device '" << name << "' is turned OFF." << endl;
    }
};

void runScope() {
    cout << "\n--- Entering Block Scope ---" << endl;
    // দুটি লোকাল স্ট্যাক অবজেক্ট তৈরি করছি
    Device devA("Router"); // ১ম তৈরি
    Device devB("Switch"); // ২য় তৈরি

    cout << "--- Leaving Block Scope ---" << endl;
    // ব্লক শেষ হওয়ার সাথে সাথে devB এবং devA ধ্বংস হবে। 
    // লক্ষ্য করুন: Switch (devB) আগে বন্ধ হবে, তারপর Router (devA)। (LIFO Order)
}

int main() {
    cout << "--- Main Started ---" << endl;
    runScope();
    cout << "--- Main Ended ---" << endl;
    return 0;
}

























/**
 * Topic: Destructor Basic
 * File: 07_Destructor_Basic.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Destructor হলো একটি বিশেষ মেম্বার ফাংশন যা অবজেক্টের জীবনাবসান বা ধ্বংস হওয়ার সময় মেমরি বা রিসোর্স মুক্ত করার জন্য 
 * স্বয়ংক্রিয়ভাবে রান হয়।
 * 
 * রুলস:
 * ১. নামের শুরুতে একটি টিল্ডা (`~`) সাইন থাকে। যেমন: `~ClassName()`
 * ২. এর কোনো প্যারামিটার বা আর্গুমেন্ট থাকে না।
 * ৩. এর কোনো রিটার্ন টাইপ থাকে না।
 * ৪. একটি ক্লাসে শুধুমাত্র একটিই ডেস্ট্রাক্টর থাকতে পারে (এটি ওভারলোড করা যায় না)।
 * ৫. Stack Objects ধ্বংসের ক্রম (LIFO Order): অবজেক্ট তৈরির রিভার্স বা উল্টো অর্ডারে ডেস্ট্রাক্টর কল হয়। 
 *    অর্থাৎ যে অবজেক্টটি সবার শেষে তৈরি হয়েছিল, সেটি সবার আগে ধ্বংস হবে (Last In, First Out)।
 */