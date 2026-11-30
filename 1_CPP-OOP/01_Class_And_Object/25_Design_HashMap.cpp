#include <iostream>
#include <vector>
#include <list>
#include <utility> // std::pair এর জন্য

using namespace std;

class MyHashMap {
private:
    int numBuckets;
    // vector of list of pairs: key-value জোড়া স্টোর করার জন্য
    vector<list<pair<int, int>>> buckets;

    int getHash(int key) {
        return key % numBuckets;
    }

public:
    MyHashMap() {
        numBuckets = 769; // প্রাইম নম্বর বাকেট সাইজ
        buckets.resize(numBuckets);
    }

    // ম্যাপে ডেটা রাখা বা আপডেট করা
    void put(int key, int value) {
        int hashIndex = getHash(key);
        auto &bucketList = buckets[hashIndex];
        
        // কি-টি অলরেডি আছে কিনা খুঁজি
        for (auto &pair : bucketList) {
            if (pair.first == key) {
                pair.second = value; // ভ্যালু আপডেট করে রিটার্ন
                return;
            }
        }
        
        // না থাকলে নতুন যুক্ত করা হচ্ছে
        bucketList.push_back({key, value});
    }

    // ম্যাপ থেকে ভ্যালু রিড করা
    int get(int key) {
        int hashIndex = getHash(key);
        const auto &bucketList = buckets[hashIndex];
        
        for (const auto &pair : bucketList) {
            if (pair.first == key) {
                return pair.second; // ভ্যালু পাওয়া গেছে
            }
        }
        return -1; // কি-টি ম্যাপে নেই
    }

    // ম্যাপ থেকে কি রিমুভ করা
    void remove(int key) {
        int hashIndex = getHash(key);
        auto &bucketList = buckets[hashIndex];
        
        for (auto it = bucketList.begin(); it != bucketList.end(); ++it) {
            if (it->first == key) {
                bucketList.erase(it); // রিমুভ করে ব্রেক
                return;
            }
        }
    }
};

int main() {
    MyHashMap hashMap;

    cout << "Putting keys: (1, 10), (2, 20)..." << endl;
    hashMap.put(1, 10);
    hashMap.put(2, 20);

    cout << "Value for key 1: " << hashMap.get(1) << " (Expected: 10)" << endl;
    cout << "Value for key 3: " << hashMap.get(3) << " (Expected: -1)" << endl;

    cout << "\nUpdating key 2 value to 200..." << endl;
    hashMap.put(2, 200);
    cout << "Value for key 2: " << hashMap.get(2) << " (Expected: 200)" << endl;

    cout << "\nRemoving key 2..." << endl;
    hashMap.remove(2);
    cout << "Value for key 2: " << hashMap.get(2) << " (Expected: -1)" << endl;

    return 0;
}




















/**
 * Topic: Class Design - LeetCode 706 (Design HashMap)
 * File: 25_Design_HashMap.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা নিজস্ব একটি 'HashMap' ডিজাইন করব। 
 * এটি HashSet এর মতোই কাজ করবে, তবে এখানে আমরা শুধুমাত্র Key রাখার পরিবর্তে Key-Value পেয়ার (pair) স্টোর করব।
 * 
 * FAANG Chaining Approach for Map:
 * ১. বালতি বা Buckets হিসেবে `std::vector<std::list<pair<int, int>>>` ব্যবহার করা হয়েছে।
 * ২. হ্যাশ ইনডেক্স বের করার সূত্র: `key % 769`
 * ৩. `put(key, value)`: যদি কি-টি আগে থেকেই থাকে তবে তার ভ্যালু আপডেট হবে, নতুবা নতুন পেয়ার লিস্টের শেষে যুক্ত হবে।
 * ৪. `get(key)`: কি-টি পাওয়া গেলে তার ভ্যালু রিটার্ন করবে, অন্যথায় -১ রিটার্ন করবে।
 * ৫. `remove(key)`: কি-টি খুঁজে বের করে লিঙ্কড লিস্ট থেকে ডিলিট করে দেবে।
 */

