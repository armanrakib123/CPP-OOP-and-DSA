#include <iostream>
#include <string>

using namespace std;

// ১. Base Class (Logger Interface)
class Logger {
public:
    virtual void log(string message) = 0;
    virtual ~Logger() {}
};

// ২. Concrete Console Logger
class ConsoleLogger : public Logger {
public:
    void log(string message) override {
        cout << "[Console Log] Info: " << message << endl;
    }
};

// ৩. Concrete File Logger (Mocking file writing)
class FileLogger : public Logger {
public:
    void log(string message) override {
        cout << "[File Log] (Writing to app.log): " << message << endl;
    }
};

// ৪. Application Service utilizing the pluggable logger
class Application {
private:
    Logger* appLogger; // Polymorphic reference

public:
    // কনস্ট্রাক্টরের মাধ্যমে লগার ইনজেক্ট করা হচ্ছে (Dependency Injection)
    Application(Logger* logger) : appLogger(logger) {}

    // লগার রান-টাইমে পরিবর্তন করার মেথড
    void setLogger(Logger* logger) {
        appLogger = logger;
    }

    void doWork() {
        appLogger->log("Application work started.");
        // কাজের লজিক...
        appLogger->log("Application work executed successfully.");
    }
};

int main() {
    cout << "--- Pluggable Logger Simulation ---" << endl;

    // লগার অবজেক্ট তৈরি
    ConsoleLogger console;
    FileLogger file;

    // প্রথমে কনসোল লগার ইনজেক্ট করে অ্যাপ্লিকেশন রান করা
    cout << "\nStarting Application with Console Logger:" << endl;
    Application app(&console);
    app.doWork();

    // রান-টাইমে লগার পরিবর্তন করে ফাইল লগার ইনজেক্ট করা
    cout << "\nSwitching to File Logger at Runtime:" << endl;
    app.setLogger(&file);
    app.doWork();

    return 0;
}






















/**
 * Topic: Pluggable Logger (Dependency Injection & Polymorphism)
 * File: 19_Pluggable_Logger.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো বড় প্রোডাকশন সার্ভারে লগার (Logger) একটি কমন প্লাগইন বা মডিউল। ডেভেলপাররা লোকাল টেস্টিংয়ের 
 * সময় কনসোলে লগ দেখতে চায়, আর প্রোডাকশন ক্লাউডে ফাইলে বা সেন্ট্রালাইজড সিস্টেমে লগ সেভ করতে চায়। 
 * এ ধরনের ইন্টারফেস প্লাগেবিলিটি অর্জনে পলিমরফিজম ব্যবহার করা হয়।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `Logger`: লগ মেসেজ হ্যান্ডেল করার ভার্চুয়াল ইন্টারফেস `log()` সেট করে।
 * ২. `ConsoleLogger` ও `FileLogger`: যথাক্রমে কনসোল এবং ফাইল আউটপুট দিয়ে `log()` ওভাররাইড করে।
 * ৩. `Application`: একটি মেইন সার্ভিস যা তার ভেতরে একটি লগার পয়েন্টার ধারণ করে (Dependency Injection)।
 */