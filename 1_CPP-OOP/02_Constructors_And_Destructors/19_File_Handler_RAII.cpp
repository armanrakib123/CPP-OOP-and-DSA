#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class FileHandler {
private:
    ofstream fileStream; // ফাইলে লেখার জন্য আউটপুট স্ট্রীম
    string filepath;

public:
    // কনস্ট্রাক্টরে ফাইল ওপেন করা
    FileHandler(string path) {
        filepath = path;
        fileStream.open(filepath, ios::out | ios::app); // Append মোডে ওপেন
        if (fileStream.is_open()) {
            cout << "[FileHandler] File successfully opened/created: " << filepath << endl;
        } else {
            cout << "[FileHandler] Failed to open file: " << filepath << endl;
        }
    }

    // ডেস্ট্রাক্টরে ফাইল অটোমেটিক ক্লোজ করা
    ~FileHandler() {
        if (fileStream.is_open()) {
            fileStream.close();
            cout << "[FileHandler] File safely closed: " << filepath << endl;
        }
    }

    // ফাইলে ডেটা লেখার মেথড
    void writeLog(string message) {
        if (fileStream.is_open()) {
            fileStream << "[LOG] " << message << "\n";
            cout << "Written to file: " << message << endl;
        } else {
            cout << "Error: File is not open. Cannot write." << endl;
        }
    }
};

void runLogger() {
    // ১. FileHandler অবজেক্ট তৈরি। (ফাইল ওপেন হলো)
    FileHandler logger("app_logs.txt");

    // ২. ফাইলে লগ লেখা হচ্ছে
    logger.writeLog("System booted.");
    logger.writeLog("Connection established with database.");

    // ৩. কোনো কন্ডিশনের কারণে আমরা ফাংশন থেকে আর্লি রিটার্ন করছি
    cout << "Simulating an early return..." << endl;
    return; 
    
    // লক্ষ্য করুন: রিটার্ন করার কারণে ফাংশন স্কোপ শেষ হবে এবং 
    // logger অবজেক্টের ডেস্ট্রাক্টর স্বয়ংক্রিয়ভাবে ফাইলটি ক্লোজ করে দেবে!
}

int main() {
    cout << "--- Main Started ---" << endl;
    runLogger();
    cout << "--- Main Ended ---" << endl;
    return 0;
}
























/**
 * Topic: File Handler RAII (Resource Acquisition Is Initialization)
 * File: 19_File_Handler_RAII.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা আরেকটি বাস্তবসম্মত RAII উদাহরণ দেখব—একটি 'FileHandler' ক্লাস।
 * 
 * রিয়াল-ওয়ার্ল্ড সমস্যা:
 * - প্রথাগতভাবে ফাইল ওপেন করার পর যদি কোডে কোনো রিটার্ন বা এরর ঘটে, তবে ডেভেলপাররা অনেক সময় `file.close()` 
 *   করতে ভুলে যান। এর ফলে ওএস রিসোর্স নষ্ট হয় এবং ফাইলটি সিস্টেমে লক হয়ে থাকে।
 * 
 * RAII সমাধান:
 * ১. কনস্ট্রাক্টরে ফাইল ওপেন করা (Acquire File Descriptor)।
 * ২. ডেস্ট্রাক্টরে ফাইল ক্লোজ করা (Release File Descriptor)।
 * ৩. এর ফলে মেইন ফাংশনে কোনো আগাম রিটার্ন (early return) বা এক্সেপশন ঘটলেও ফাইলটি স্বয়ংক্রিয়ভাবে বন্ধ হওয়ার গ্যারান্টি থাকে।
 */