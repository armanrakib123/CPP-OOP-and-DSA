#include <iostream>
#include <string>

using namespace std;

class Logger {
public:
    Logger() {
        cout << "[Logger Constructor] Temp logger created." << endl;
    }

    ~Logger() {
        cout << "[Logger Destructor] Temp logger destroyed." << endl;
    }

    void logMessage(string msg) {
        cout << "LOG: " << msg << endl;
    }
};

class SumCalculator {
public:
    int add(int a, int b) {
        return a + b;
    }
};

// একটি ফাংশন যা Logger অবজেক্ট প্যারামিটার হিসেবে নেয়
void printLog(Logger logger, string text) {
    logger.logMessage(text);
}

int main() {
    cout << "--- Main Started ---" << endl;

    // ১. নাম ছাড়া সরাসরি অবজেক্ট তৈরি করে মেথড কল করা:
    // Logger() অবজেক্টটির কোনো নাম নেই। এটি কল হবে, প্রিন্ট করবে এবং লাইনের শেষেই ধ্বংস হয়ে যাবে।
    cout << "\nCreating and calling anonymous Logger object:" << endl;
    Logger().logMessage("System initialization successful.");
    cout << "Line ended. Notice that destructor was called BEFORE this print!" << endl;

    cout << "-----------------------------------------------" << endl;

    // ২. ফাংশন প্যারামিটার হিসেবে Anonymous অবজেক্ট পাস করা:
    cout << "\nPassing anonymous Logger object to a function:" << endl;
    printLog(Logger(), "Database backup completed.");
    cout << "Line ended." << endl;

    cout << "-----------------------------------------------" << endl;

    // ৩. আরেকটি ছোট্ট উদাহরণ:
    cout << "\nUsing anonymous SumCalculator to add numbers:" << endl;
    int result = SumCalculator().add(15, 25); // মেমরি অবজেক্ট তৈরি হয়ে সাথে সাথেই যোগ করে ভ্যালু দিয়ে নিজে ধ্বংস হয়ে যাবে
    cout << "Result: " << result << endl;

    cout << "\n--- Main Ending ---" << endl;
    return 0;
}

























/**
 * Topic: Anonymous Objects (Temporary Objects)
 * File: 20_Anonymous_Object.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ কোনো নাম ছাড়াই যদি কোনো অবজেক্ট তৈরি করা হয়, তবে তাকে Anonymous Object বা Temporary Object বলা হয়।
 * 
 * কেন এবং কখন ব্যবহার করা হয়?
 * ১. স্বল্পস্থায়ী ব্যবহার: যখন কোনো অবজেক্টের কাজ মাত্র একটি লাইনেই সীমাবদ্ধ থাকে এবং পরবর্তীতে 
 *    সেটিকে আর ব্যবহারের প্রয়োজন পড়ে না।
 * ২. মেমরি ও কোড রিডাকশন: অতিরিক্ত ভ্যারিয়েবলের নাম ডিক্লেয়ার করা এবং মেমরি দখল করা থেকে বাঁচতে।
 * ৩. মেথড চেইনিং বা সরাসরি ফাংশন প্যারামিটার হিসেবে পাঠাতে।
 * 
 * লাইফটাইম রুল:
 * - Anonymous অবজেক্ট যে লাইনে তৈরি হয়, ঠিক সেই লাইনের কাজ শেষ হওয়া মাত্রই (Expression এর শেষে) ধ্বংস হয়ে যায়। 
 *   অর্থাৎ এর স্থায়িত্ব অত্যন্ত ক্ষণস্থায়ী।
 */