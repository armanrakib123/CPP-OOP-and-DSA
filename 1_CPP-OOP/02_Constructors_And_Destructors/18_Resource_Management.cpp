#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class ResourceManager {
private:
    int* data;
    int size;

public:
    // ১. সাধারণ কনস্ট্রাক্টর
    ResourceManager(int s) : size(s), data(new int[s]) {
        cout << "[Constructor] Allocated array of size " << size << endl;
    }

    // ২. Rule 1: Destructor (রিসোর্স রিলিজ)
    ~ResourceManager() {
        delete[] data;
        cout << "[Destructor] Memory cleaned up." << endl;
    }

    // ৩. Rule 2: Copy Constructor (Deep Copy)
    ResourceManager(const ResourceManager &other) : size(other.size), data(new int[other.size]) {
        copy(other.data, other.data + other.size, data);
        cout << "[Copy Constructor] Deep copy completed." << endl;
    }

    // ৪. Rule 3: Copy Assignment Operator (কপি অ্যাসাইনমেন্ট)
    // সেলফ-অ্যাসাইনমেন্ট (self-assignment like a = a) প্রটেকশন করা হয়েছে।
    ResourceManager& operator=(const ResourceManager &other) {
        cout << "[Copy Assignment] Copying resources..." << endl;
        if (this == &other) return *this; // self-assignment check

        // পুরনো মেমরি ডিলিট করা
        delete[] data;

        // নতুন মেমরি ও ডেটা কপি
        size = other.size;
        data = new int[size];
        copy(other.data, other.data + other.size, data);
        
        return *this;
    }

    // ৫. Rule 4: Move Constructor (রিসোর্স চুরি)
    ResourceManager(ResourceManager &&other) noexcept : data(other.data), size(other.size) {
        other.data = nullptr; // উৎস অবজেক্টকে শূন্য করা
        other.size = 0;
        cout << "[Move Constructor] Resource stolen successfully." << endl;
    }

    // ৬. Rule 5: Move Assignment Operator (মুভ অ্যাসাইনমেন্ট)
    ResourceManager& operator=(ResourceManager &&other) noexcept {
        cout << "[Move Assignment] Moving resources..." << endl;
        if (this == &other) return *this; // self-assignment check

        // নিজের মেমরি ডিলিট করা
        delete[] data;

        // অন্য অবজেক্টের মান চুরি
        data = other.data;
        size = other.size;

        // অন্য অবজেক্টকে শূন্য করা
        other.data = nullptr;
        other.size = 0;

        return *this;
    }
};

int main() {
    cout << "--- Initializing r1 ---" << endl;
    ResourceManager r1(10);

    cout << "\n--- Initializing r2 via Copy Constructor ---" << endl;
    ResourceManager r2 = r1; // Copy Constructor

    cout << "\n--- Assigning r1 to r2 via Copy Assignment ---" << endl;
    r2 = r1; // Copy Assignment Operator

    cout << "\n--- Initializing r3 via Move Constructor ---" << endl;
    ResourceManager r3 = std::move(r1); // Move Constructor (r1 ফাঁকা হয়ে গেল)

    cout << "\n--- Assigning r3 to r2 via Move Assignment ---" << endl;
    r2 = std::move(r3); // Move Assignment Operator (r3 ফাঁকা হয়ে গেল)

    cout << "\n--- End of Main ---" << endl;
    return 0;
}





























/**
 * Topic: Resource Management - The Rule of Three & The Rule of Five
 * File: 18_Resource_Management.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ প্রফেশনাল লেভেলের রিসোর্স ম্যানেজমেন্টের জন্য ২টি অতি গুরুত্বপূর্ণ রুলস রয়েছে যা প্রতিটি FAANG ইন্টারভিউতে জিজ্ঞেস করা হয়:
 * 
 * ১. Rule of Three (C++98):
 *    - যদি আপনার ক্লাসে ডাইনামিক রিসোর্স (যেমন- হিপ মেমরি, ফাইল পয়েন্টার) থাকে এবং আপনাকে নিচের ৩টির যেকোনো একটি 
 *      ম্যানুয়ালি লিখতে হয়, তবে বাকি ২টি-ও অবশ্যই লিখতে হবে:
 *      (ক) Destructor
 *      (খ) Copy Constructor
 *      (g) Copy Assignment Operator (`operator=`)
 * 
 * ২. Rule of Five (C++11):
 *    - মডার্ন C++ এ মুভ সেম্যান্টিকস আসার পর এটি ৫টিতে উন্নীত হয়েছে। পারফরম্যান্স বৃদ্ধির জন্য উপরোক্ত ৩টি ছাড়াও 
 *      বাকি ২টি-ও লিখতে হবে:
 *      (ঘ) Move Constructor
 *      (ঙ) Move Assignment Operator
 * 
 * এই ফাইলে আমরা একটি সম্পূর্ণ 'Rule of Five' কমপ্লায়েন্ট রিসোর্স ক্লাস ডিজাইন করা শিখব।
 */