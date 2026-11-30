#include <iostream>
#include <string>

using namespace std;

class DatabaseLogger {
private:
    string instanceName;

public:
    DatabaseLogger(string name) {
        instanceName = name;
        cout << "[Logger Constructor] Instance '" << instanceName << "' created and initialized." << endl;
    }

    ~DatabaseLogger() {
        cout << "[Logger Destructor] Instance '" << instanceName << "' is being destroyed." << endl;
    }

    void log(string message) {
        cout << "[" << instanceName << " Log] " << message << endl;
    }
};

void accessLoggerDemo() {
    cout << "\n--- Entering accessLoggerDemo ---" << endl;
    
    // ১. স্ট্যাটিক অবজেক্ট (Static Object)
    // এটি শুধুমাত্র প্রথম কলের সময় তৈরি হবে।
    static DatabaseLogger staticLog("Static_Logger_Instance");

    // ২. সাধারণ স্ট্যাক অবজেক্ট (Normal Stack Object)
    // এটি প্রতিবার কল করার সময় তৈরি ও ধ্বংস হবে।
    DatabaseLogger tempLog("Temp_Stack_Logger");

    staticLog.log("System Status: OK");
    tempLog.log("Temporary Status Check");

    cout << "--- Leaving accessLoggerDemo ---" << endl;
    // এখানে Temp_Stack_Logger ধ্বংস হবে, কিন্তু Static_Logger_Instance মেমরিতে থেকে যাবে।
}

int main() {
    cout << "--- Main Started ---" << endl;
    
    cout << "\nCalling accessLoggerDemo for the FIRST time:" << endl;
    accessLoggerDemo();

    cout << "\nCalling accessLoggerDemo for the SECOND time:" << endl;
    accessLoggerDemo(); // লক্ষ্য করুন: Static Logger আর তৈরি হবে না, শুধুমাত্র Temp Logger আবার তৈরি হবে।

    cout << "\n--- Main Ending ---" << endl;
    return 0;
}
// মেইন ফাংশন শেষ হওয়ার পর Static_Logger_Instance এর ডেস্ট্রাক্টর কল হবে।

























/**
 * Topic: Static Object Lifetime
 * File: 12_Static_Object_Lifetime.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা C++ এর 'Static Object' এর জীবনকাল ও আচরণ নিয়ে কথা বলব।
 * 
 * ১. Static Object কী?
 *    যখন আমরা কোনো ফাংশন বা ব্লকের ভেতরে `static` কি-ওয়ার্ড দিয়ে একটি অবজেক্ট তৈরি করি, তখন তাকে লোকাল স্ট্যাটিক অবজেক্ট বলা হয়।
 * 
 * ২. লাইফটাইম রুলস (Lifetime Rules):
 *    - সাধারণ লোকাল অবজেক্ট ফাংশনের স্কোপ শেষ হলেই সাথে সাথে ধ্বংস হয়ে যায়।
 *    - কিন্তু স্ট্যাটিক অবজেক্ট ফাংশন শেষ হলেও ধ্বংস হয় না। এটি মেমরিতে তার স্টেট বজায় রাখে।
 *    - প্রথমবার যখন ফাংশনটি কল হয় এবং কন্ট্রোল ওই লাইনে আসে, শুধুমাত্র তখনই স্ট্যাটিক অবজেক্টের কনস্ট্রাক্টর একবারের জন্য রান হয়। 
 *      পরবর্তী কলগুলোতে কনস্ট্রাক্টর আর রান হয় না।
 *    - পুরো প্রোগ্রাম এক্সিকিউশন শেষ হওয়ার সময় (main ফাংশন শেষ হয়ে যাওয়ার পর) স্ট্যাটিক অবজেক্টের ডেস্ট্রাক্টর স্বয়ংক্রিয়ভাবে রান হয়।
 */