#include <iostream>
#include <string>

using namespace std;

// ১. Function Overloading এর মাধ্যমে স্ট্যাটিক পলিমরফিজম
class Logger {
public:
    void log(int errorCode) {
        cout << "[Static Link] Error Code Logged: " << errorCode << endl;
    }

    void log(string errorMessage) {
        cout << "[Static Link] Error Message Logged: " << errorMessage << endl;
    }
};

// ২. Template Function এর মাধ্যমে স্ট্যাটিক পলিমরফিজম (জেনেরিক ডেটা প্রিন্টার)
template <typename T>
void printVal(T data) {
    cout << "Generic Data: " << data << endl;
}

int main() {
    cout << "--- Compile-Time Polymorphism ---" << endl;

    // ফাংশন ওভারলোডিং টেস্ট
    Logger myLog;
    myLog.log(404);             // কম্পাইলার জানে এটি log(int)
    myLog.log("Not Found");     // কম্পাইলার জানে এটি log(string)

    cout << "\nTemplate-based Static Polymorphism:" << endl;
    // টেমপ্লেট মেথড টেস্ট (কম্পাইলার রান-টাইম ডিসিশন ছাড়াই টাইপ ডিটেক্ট করে কোড জেনারেট করে নেয়)
    printVal(100);       // T = int
    printVal(99.95);     // T = double
    printVal("Success"); // T = string/char*

    return 0;
}


























/**
 * Topic: Compile-Time Polymorphism (Static Polymorphism)
 * File: 08_Compile_Time_Polymorphism.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Compile-Time Polymorphism (কম্পাইল-টাইম পলিমরফিজম) বা স্ট্যাটিক পলিমরফিজম হলো 
 * এমন একটি প্রক্রিয়া যেখানে কম্পাইলার কোড বিল্ড করার সময়ই ডিসাইড করে ফেলে কোন ফাংশনটি রান হবে।
 * 
 * এর প্রধান মাধ্যমগুলো হলো:
 * ১. Function Overloading (ফাংশন ওভারলোডিং)
 * ২. Operator Overloading (অপারেটর ওভারলোডিং)
 * ৩. Templates (টেমপ্লেট) - যা জেনেরিক প্রোগ্রামিং করতে সাহায্য করে।
 * 
 * সুবিধা:
 * - রান-টাইমে ভিপিটিআর (VPTR) বা ভিটেবল (VTable) লুকআপ করার দরকার হয় না, তাই এটি অত্যন্ত ফাস্ট (Performance Efficient)।
 */