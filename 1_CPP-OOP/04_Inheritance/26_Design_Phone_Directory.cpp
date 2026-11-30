#include <iostream>
#include <queue>
#include <unordered_set>

using namespace std;

// ১. Base Class: Generic Resource/Number Pool
class NumberPool {
protected:
    queue<int> availableNumbers;         // কোন কোন নাম্বার খালি আছে তার কিউ (FIFO)
    unordered_set<int> allocatedNumbers; // কোন কোন নাম্বার বুকড আছে তার সেট
    int maxLimit;

public:
    NumberPool(int limit) {
        maxLimit = limit;
        // শুরুতে সব নাম্বার খালি পুলে যোগ করা হচ্ছে
        for (int i = 0; i < maxLimit; i++) {
            availableNumbers.push(i);
        }
    }

    // পুল থেকে একটি ফ্রি নাম্বার নেওয়া
    int rentNumber() {
        if (availableNumbers.empty()) return -1;
        
        int num = availableNumbers.front();
        availableNumbers.pop();
        allocatedNumbers.insert(num);
        return num;
    }

    // পুলে একটি নাম্বার ফেরত দেওয়া
    void returnNumber(int num) {
        // যদি নাম্বারটি ইতিমধ্যে বুকড থাকে তবেই রিলিজ করব
        if (allocatedNumbers.count(num)) {
            allocatedNumbers.erase(num);
            availableNumbers.push(num);
        }
    }

    // নাম্বারটি এভেলেবল (ফ্রি) আছে কিনা চেক করা
    bool isFree(int num) {
        if (num < 0 || num >= maxLimit) return false;
        return !allocatedNumbers.count(num); // Allocated সেটে না থাকার মানে এটি ফ্রি
    }
};

// ২. Derived Class: PhoneDirectory (NumberPool কে ইনহেরিট করছে)
class PhoneDirectory : public NumberPool {
public:
    // বেস ক্লাসের কনস্ট্রাক্টর কল করছি
    PhoneDirectory(int maxNumbers) : NumberPool(maxNumbers) {
        cout << "[System] Phone Directory initialized with max numbers: " << maxNumbers << endl;
    }

    // একটি অব্যবহৃত (unassigned) নাম্বার প্রদান করবে
    int get() {
        int num = rentNumber(); // Base Class method call
        if (num != -1) {
            cout << "Assigned Phone Number: " << num << endl;
        } else {
            cout << "[Error] No phone numbers available!" << endl;
        }
        return num;
    }

    // চেক করবে নাম্বারটি ফ্রি আছে কিনা
    bool check(int number) {
        return isFree(number); // Base Class method call
    }

    // নম্বরটি রিলিজ (মুক্ত) করে দেবে
    void release(int number) {
        returnNumber(number); // Base Class method call
        cout << "Released Phone Number: " << number << endl;
    }
};

int main() {
    // ৩টি নাম্বারের ডিরেক্টরি
    PhoneDirectory directory(3);

    // ১. দুটি নাম্বার তোলা
    directory.get(); // ০ নাম্বার বুক হবে
    directory.get(); // ১ নাম্বার বুক হবে

    // ২. নাম্বার বুকড কিনা চেক
    cout << "Is number 2 free? " << (directory.check(2) ? "Yes" : "No") << " (Expected: Yes)" << endl;
    cout << "Is number 0 free? " << (directory.check(0) ? "Yes" : "No") << " (Expected: No)" << endl;

    // ৩. ৩য় নাম্বারটি তোলা
    directory.get(); // ২ নাম্বার বুক হবে

    // ৪. অতিরিক্ত নাম্বারের চেষ্টা
    directory.get(); // -১ রিটার্ন করবে (Empty)

    // ৫. ০ নাম্বার রিলিজ করা
    directory.release(0);

    // ৬. রিলিজের পর চেক
    cout << "Is number 0 free now? " << (directory.check(0) ? "Yes" : "No") << " (Expected: Yes)" << endl;

    return 0;
}























/**
 * Topic: System Design - LeetCode 379 (Design Phone Directory)
 * File: 26_Design_Phone_Directory.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 379 প্রবলেম। একটি টেলিকম কোম্পানির ফোন নাম্বার ডিস্ট্রিবিউশন বা ডিরেক্টরি সিস্টেম ডিজাইন।
 * 
 * ইনহেরিটেন্স ডিজাইন:
 * ১. Base Class `NumberPool`: নাম্বার ডিস্ট্রিবিউশনের জন্য একটি ফাঁকা পুল (Free Pool) এবং 
 *    অ্যালোকোশন স্টেট ম্যানেজ করার জেনেরিক মেকানিজম ধারণ করে (যেমন- Queue এবং Set দিয়ে হ্যান্ডলিং)।
 * ২. Derived Class `PhoneDirectory : public NumberPool`: বেস ক্লাসের মেথডগুলো ব্যবহার করে ফোন ডিরেক্টরির 
 *    নির্দিষ্ট রুলস ও পাবলিক মেথডগুলো (`get`, `check`, `release`) এক্সপোজ করে।
 */