#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

using namespace std;

// ১. Base Interface
class UniqueStreamHandler {
public:
    virtual void add(int value) = 0;
    virtual int showFirstUnique() = 0;
    virtual ~UniqueStreamHandler() {}
};

// ২. Concrete Implementation
class FirstUnique : public UniqueStreamHandler {
private:
    queue<int> q; // ক্রমানুসারে ডেটা রাখার জন্য
    unordered_map<int, int> freq; // প্রতিটি সংখ্যার ফ্রিকোয়েন্সি ট্র্যাক করার জন্য

public:
    // কনস্ট্রাক্টর: শুরুতে কিছু ডাটা দিয়ে অবজেক্ট তৈরি হতে পারে
    FirstUnique(vector<int>& nums) {
        for (int num : nums) {
            add(num);
        }
    }

    // স্ট্রিমে নতুন ডেটা অ্যাড করা (O(1) Time)
    void add(int value) override {
        q.push(value);
        freq[value]++;
    }

    // প্রথম ইউনিক সংখ্যা বের করা (Amortized O(1) Time)
    int showFirstUnique() override {
        // কিউয়ের সামনে থাকা সংখ্যাটি যদি একাধিকবার এসে থাকে, তবে তাকে কিউ থেকে ফেলে দেব
        // কারণ সেটি আর ইউনিক নেই। 
        while (!q.empty() && freq[q.front()] > 1) {
            q.pop();
        }

        // লুপ শেষে যদি কিউ খালি হয়ে যায়, মানে কোনো ইউনিক সংখ্যা নেই
        if (q.empty()) {
            return -1;
        }

        // কিউয়ের প্রথম ইলিমেন্টটিই হলো প্রথম ইউনিক সংখ্যা
        return q.front();
    }
};

int main() {
    cout << "--- First Unique Number in Data Stream ---" << endl;

    vector<int> initialData = {2, 3, 5};
    
    // পলিমরফিক পয়েন্টার
    UniqueStreamHandler* stream = new FirstUnique(initialData);

    cout << "First Unique: " << stream->showFirstUnique() << " (Expected: 2)" << endl;

    cout << "Adding 5 to stream..." << endl;
    stream->add(5);
    cout << "First Unique: " << stream->showFirstUnique() << " (Expected: 2)" << endl;

    cout << "Adding 2 to stream..." << endl;
    stream->add(2);
    // ২ এবং ৫ উভয়ই এখন ২ বার এসেছে। প্রথম ইউনিক এখন ৩ হওয়া উচিত।
    cout << "First Unique: " << stream->showFirstUnique() << " (Expected: 3)" << endl;

    cout << "Adding 3 to stream..." << endl;
    stream->add(3);
    // সব সংখ্যাই রিপিট হয়ে গেছে
    cout << "First Unique: " << stream->showFirstUnique() << " (Expected: -1)" << endl;

    delete stream;
    return 0;
}























/**
 * Topic: System Design - LeetCode 1429 (First Unique Number) using Polymorphism
 * File: 25_Design_First_Unique_Number.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1429 প্রবলেম। একটি ডাইনামিক ডাটা স্ট্রিমে একের পর এক সংখ্যা আসবে। 
 * আমাদেরকে যেকোনো মুহূর্তে সেই স্ট্রিমের "প্রথম ইউনিক (যেই সংখ্যাটি মাত্র ১ বার এসেছে)" সংখ্যাটি 
 * বের করে দিতে হবে। যদি কোনো ইউনিক সংখ্যা না থাকে, তবে -১ রিটার্ন করতে হবে।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `UniqueStreamHandler`: ডাটা স্ট্রিমে সংখ্যা যোগ করার এবং প্রথম ইউনিক সংখ্যা 
 *    খোঁজার একটি পলিমরফিক ইন্টারফেস।
 * ২. Derived Class `FirstUnique`: একটি `queue` (অর্ডার মেইনটেইন করার জন্য) এবং 
 *    একটি `unordered_map` (ফ্রিকোয়েন্সি ট্র্যাক করার জন্য) ব্যবহার করে এই ক্লাসটি 
 *    অত্যন্ত দ্রুত (Amortized O(1)) পারফরম্যান্স নিশ্চিত করবে।
 */
