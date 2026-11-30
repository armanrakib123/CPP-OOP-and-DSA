#include <iostream>
#include <string>

using namespace std;

class SmartPhone {
public:
    void makeCall() {
        cout << "[Phone] Making voice call..." << endl;
    }
};

class iPhone : public SmartPhone {
public:
    // চাইল্ডের নিজস্ব ইউনিক ফিচার
    void useFaceID() {
        cout << "[iPhone Only] Scanning face using FaceID..." << endl;
    }
};

int main() {
    cout << "--- Base Class Pointer & Upcasting ---" << endl;

    iPhone myPhone;

    // আপকাস্টিং: Base Class Pointer holding Derived Class Object address
    SmartPhone* phonePtr = &myPhone;

    // ১. বেস ক্লাসের মেথড কল করা (বৈধ)
    phonePtr->makeCall();

    // ২. চাইল্ড ক্লাসের নিজস্ব মেথড কল করার চেষ্টা (অবৈধ)
    // phonePtr->useFaceID(); // Error! কম্পাইলার বলবে SmartPhone ক্লাসে useFaceID নামের কোনো মেম্বার নেই।

    cout << "Direct call 'useFaceID()' via base pointer is compile error." << endl;
    cout << "To access child-specific features, we need to downcast or use virtual interfaces." << endl;

    return 0;
}
























/**
 * Topic: Base Class Pointer & Upcasting
 * File: 09_Base_Class_Pointer.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ পলিমরফিজম বোঝার জন্য "Base Class Pointer" এর কার্যপ্রণালী খুব ভালোভাবে শেখা দরকার।
 * 
 * আপকাস্টিং (Upcasting):
 * - যখন আমরা একটি Derived (চাইল্ড) ক্লাসের অবজেক্টের অ্যাড্রেসকে Base (প্যারেন্ট) ক্লাসের পয়েন্টারে রাখি, 
 *   তখন তাকে Upcasting বলে। এটি স্বয়ংক্রিয়ভাবে ঘটে (Implicitly)।
 * 
 * সীমাবদ্ধতা (Limitations):
 * - একটি Base Class Pointer শুধুমাত্র সেই মেথড বা ভ্যারিয়েবলগুলো দেখতে পায়, যা Base ক্লাসের ভেতরে ডিফাইন করা আছে।
 * - চাইল্ড ক্লাসের নিজস্ব কোনো এক্সক্লুসিভ মেম্বার (যা বেস ক্লাসে নেই) বেস পয়েন্টার দিয়ে সরাসরি অ্যাক্সেস করা যায় না।
 */