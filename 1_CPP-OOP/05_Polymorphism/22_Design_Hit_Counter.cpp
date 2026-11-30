#include <iostream>
#include <vector>

using namespace std;

// ১. Base Counter Interface
class BaseCounter {
public:
    virtual void hit(int timestamp) = 0;
    virtual int getHits(int timestamp) = 0;
    virtual ~BaseCounter() {}
};

// ২. Concrete Sliding Window Hit Counter
class TimeWindowHitCounter : public BaseCounter {
private:
    vector<int> times; // প্রতি সেকেন্ডের টাইমস্ট্যাম্প স্টোর করার জন্য
    vector<int> hits;  // প্রতি সেকেন্ডের টোটাল হিট কাউন্ট করার জন্য

public:
    TimeWindowHitCounter() {
        times.resize(300, 0); // ৫ মিনিট = ৩০০ সেকেন্ড
        hits.resize(300, 0);
    }

    // টাইমস্ট্যাম্প রিসিভ করা (O(1) Time Complexity)
    void hit(int timestamp) override {
        int index = timestamp % 300;
        
        // যদি পূর্বে রেকর্ড করা টাইমস্ট্যাম্প বর্তমানের সাথে না মিলে, তার অর্থ হলো উইন্ডো ঘুরে এসেছে।
        // তাই পুরানো হিট ডাটা রিসেট করে নতুন হিট স্টার্ট করতে হবে।
        if (times[index] != timestamp) {
            times[index] = timestamp;
            hits[index] = 1; // নতুন উইন্ডোর প্রথম হিট
        } else {
            hits[index]++; // একই সেকেন্ডে একাধিক হিট বাড়লে যোগ হবে
        }
    }

    // শেষ ৩০০ সেকেন্ডের মধ্যে আসা মোট হিট কাউন্ট (O(300) -> O(1) Time Complexity)
    int getHits(int timestamp) override {
        int totalHits = 0;
        for (int i = 0; i < 300; i++) {
            // যদি কোনো রেকর্ড করা হিট শেষ ৩০০ সেকেন্ডের মধ্যে হয়, তবে যোগ হবে
            if (timestamp - times[i] < 300) {
                totalHits += hits[i];
            }
        }
        return totalHits;
    }
};

int main() {
    cout << "--- Hit Counter System Design ---" << endl;

    // পলিমরফিক পয়েন্টার দিয়ে কাউন্টার ইন্ট্যান্সিয়েশন
    BaseCounter* counter = new TimeWindowHitCounter();

    // ১. সেকেন্ড ১, ২ ও ৩ এ হিট রেকর্ড
    counter->hit(1);
    counter->hit(2);
    counter->hit(3);
    
    // সেকেন্ড ৪ এ মোট হিট চেক (৩টি পাওয়া উচিত)
    cout << "Hits at timestamp 4: " << counter->getHits(4) << " (Expected: 3)" << endl;

    // ২. সেকেন্ড ৩০০ তে আর একটি হিট রেকর্ড
    counter->hit(300);

    // সেকেন্ড ৩০০ তে মোট হিট চেক (৪টি পাওয়া উচিত)
    cout << "Hits at timestamp 300: " << counter->getHits(300) << " (Expected: 4)" << endl;

    // ৩. সেকেন্ড ৩০১ এ চেক (টাইমস্ট্যাম্প ১ এর হিটটি বাদ যাবে কারণ এটি ৩০০ সেকেন্ডের বেশি পুরানো)
    cout << "Hits at timestamp 301: " << counter->getHits(301) << " (Expected: 3)" << endl;

    delete counter;
    return 0;
}























/**
 * Topic: System Design - LeetCode 362 (Design Hit Counter) using Polymorphism
 * File: 22_Design_Hit_Counter.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 362 প্রবলেম। একটি সিস্টেমের হিট কাউন্টার ডিজাইন করতে হবে যা শেষ ৫ মিনিটে (৩০০ সেকেন্ড) 
 * কতগুলো রিকোয়েস্ট এসেছে তা হিসাব রাখতে পারে।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `BaseCounter`: এটি একটি জেনেরিক কাউন্টার ইন্টারফেস। এতে ভার্চুয়াল মেথড `hit()` এবং 
 *    `getHits()` থাকবে।
 * ২. Derived Class `TimeWindowHitCounter`: এটি ৩০০ সাইজের দুটি অ্যারে (hits এবং times) ব্যবহার করে ও(১) 
 *    সময়ে অত্যন্ত দক্ষভাবে শেষ ৩০০ সেকেন্ডের স্লাইডিং উইন্ডো ক্যালকুলেশন করবে।
 */