#include <iostream>
#include <string>

using namespace std;

class Computer {
private:
    // ১. Private Nested Class: এই CPU ক্লাসটিকে কম্পিউটার ক্লাসের বাইরে থেকে দেখা বা ব্যবহার করা যাবে না।
    class CPU {
    private:
        string model;
        int cores;

    public:
        CPU(string cpuModel, int cpuCores) {
            model = cpuModel;
            cores = cpuCores;
        }

        void runProcessing() {
            cout << "CPU [" << model << " with " << cores << " Cores] is processing tasks..." << endl;
        }
    };

    // ২. Computer ক্লাসের প্রাইভেট মেম্বার হিসেবে CPU এর একটি পয়েন্টার রাখছি
    CPU* processor; 
    string computerBrand;

public:
    Computer(string brand, string cpuModel, int cores) {
        computerBrand = brand;
        // ৩. আউটার ক্লাসের কনস্ট্রাক্টর ভেতরের ক্লাসের অবজেক্ট তৈরি করছে
        processor = new CPU(cpuModel, cores);
    }

    void bootSystem() {
        cout << "Booting " << computerBrand << " Computer..." << endl;
        // ৪. আউটার ক্লাস তার ভেতরের প্রাইভেট মেথড কল করতে পারে
        processor->runProcessing();
    }

    ~Computer() {
        delete processor; // ডাইনামিকালি তৈরি করা CPU ধ্বংস করা হচ্ছে
        cout << "Computer shut down, CPU memory released." << endl;
    }
};

int main() {
    // Computer এর একটি অবজেক্ট তৈরি করছি
    Computer myPC("Asus ROG", "AMD Ryzen 9", 16);
    myPC.bootSystem();

    // চেষ্টা করি CPU অবজেক্ট সরাসরি বাইরে তৈরি করার:
    // Computer::CPU myCpu("Intel i7", 8); 
    // কম্পাইলার এরর দেবে: 'CPU' is a private member of 'Computer'
    // এটি সিস্টেমের সিকিউরিটি ও এনক্যাপসুলেশন নিশ্চিত করে।

    return 0;
}




























/**
 * Topic: Class Inside Class (Private Nested Class for Encapsulation)
 * File: 16_Class_Inside_Class.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা দেখব কীভাবে একটি ক্লাসের ভেতরে আরেকটি ক্লাসকে প্রাইভেট (Private) জোনে রাখা যায়। 
 * একে Private Nested Class বলা হয়।
 * 
 * কেন ব্যবহার করব?
 * - যখন আমরা চাই না যে ভেতরের ক্লাসটি বাইরের কেউ সরাসরি অ্যাক্সেস করুক বা অবজেক্ট বানাক। 
 *   ভেতরের ক্লাসটি হবে শুধুমাত্র বাইরের ক্লাসের একান্ত নিজস্ব সিক্রেট প্রোপার্টি।
 * - উদাহরণ: একটি Secure Computer ক্লাসের ভেতর সিক্রেট প্রসেসর (CPU) বা কার্নেল (Kernel) ক্লাস থাকতে পারে, 
 *   যা কম্পিউটার ক্লাসের ভেতরেই তৈরি ও ধ্বংস হবে। বাইরে থেকে কেউ CPU অবজেক্ট তৈরি করতে পারবে না।
 */