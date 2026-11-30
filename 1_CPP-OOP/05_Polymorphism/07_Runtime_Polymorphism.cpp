#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ১. Base Class
class PrinterJob {
protected:
    string filename;

public:
    PrinterJob(string file) : filename(file) {}

    // ভার্চুয়াল মেথড
    virtual void print() {
        cout << "[Generic Printer] Printing generic file: " << filename << endl;
    }

    virtual ~PrinterJob() {} // ভার্চুয়াল ডেসট্রাক্টর
};

// ২. Derived Class: PDF Job
class PDFJob : public PrinterJob {
public:
    PDFJob(string file) : PrinterJob(file) {}

    void print() override {
        cout << "[PDF Printer] Rendering and printing PDF file: " << filename << endl;
    }
};

// ৩. Derived Class: Image Job
class ImageJob : public PrinterJob {
public:
    ImageJob(string file) : PrinterJob(file) {}

    void print() override {
        cout << "[Image Printer] Adjusting DPI and printing Image: " << filename << endl;
    }
};

int main() {
    cout << "--- Runtime Polymorphism Simulation ---" << endl;

    // আমরা রান-টাইমে যেকোনো টাইপের জব পুলে রাখতে পারি
    vector<PrinterJob*> printQueue;

    printQueue.push_back(new PDFJob("resume.pdf"));
    printQueue.push_back(new ImageJob("scenery.png"));
    printQueue.push_back(new PDFJob("report.pdf"));

    cout << "\nExecuting Print Queue:" << endl;
    // পলিমরফিক এক্সিকিউশন: একই লুপে ভিন্ন ভিন্ন অবজেক্টের নিজ নিজ মেথড কল হচ্ছে!
    for (PrinterJob* job : printQueue) {
        job->print(); // Runtime resolution!
    }

    // মেমরি পরিষ্কার করা
    for (PrinterJob* job : printQueue) {
        delete job;
    }

    return 0;
}





















/**
 * Topic: Runtime Polymorphism (Dynamic Binding)
 * File: 07_Runtime_Polymorphism.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Runtime Polymorphism (রান-টাইম পলিমরফিজম) বা ডাইনামিক পলিমরফিজম হলো ওওপির অত্যন্ত শক্তিশালী একটি ফিচার।
 * 
 * এটি কখন ঘটে?
 * - যখন আমরা চাইল্ড ক্লাসের অবজেক্টকে প্যারেন্ট ক্লাসের পয়েন্টার বা রেফারেন্স দিয়ে নির্দেশ করি এবং 
 *   প্যারেন্ট ক্লাসের ভার্চুয়াল মেথডটি রান-টাইমে কল করি।
 * - তখন প্রোগ্রাম রান হওয়ার সময় সিচুয়েশনের ওপর নির্ভর করে সঠিক অবজেক্টের মেথডটি স্বয়ংক্রিয়ভাবে কল হয়।
 * 
 * বাস্তব উদাহরণ:
 * - একটি ডকুমেন্ট প্রিন্টার সিস্টেম যেখানে বিভিন্ন ধরণের প্রিন্ট জব (PDF, Image, Text) থাকতে পারে। 
 *   সবাই একটি সাধারণ `PrinterJob` কে ইনহেরিট করে।
 */