#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

// ১. Base Interface (Abstract Class)
class BaseKeyValueStore {
public:
    virtual void set(string key, string value, int timestamp) = 0;
    virtual string get(string key, int timestamp) = 0;
    virtual ~BaseKeyValueStore() {}
};

// ২. Concrete Implementation (TimeMap)
class TimeMap : public BaseKeyValueStore {
private:
    // প্রতিটি Key এর আন্ডারে (Timestamp, Value) পেয়ারের ভেক্টর থাকবে।
    // যেহেতু টাইমস্ট্যাম্পগুলো ইনক্রিজিং অর্ডারে আসে, তাই ভেক্টরটি বাই ডিফল্ট সর্টেড থাকবে।
    unordered_map<string, vector<pair<int, string>>> store;

public:
    TimeMap() {}

    // O(1) Amortized Time Complexity
    void set(string key, string value, int timestamp) override {
        store[key].push_back({timestamp, value});
    }

    // O(log N) Time Complexity using Binary Search
    string get(string key, int timestamp) override {
        // যদি Key-টি স্টোরে না থাকে
        if (store.find(key) == store.end()) {
            return "";
        }

        const auto& pairs = store[key];
        
        // বাইনারি সার্চ (upper_bound): এমন একটি পয়েন্টার বের করবে যা টার্গেট টাইমস্ট্যাম্পের চেয়ে বড়।
        // যেহেতু আমরা টার্গেটের সমান বা তার চেয়ে ছোট টাইমস্ট্যাম্প চাই, তাই পয়েন্টার থেকে ১ মাইনাস করব।
        // Custom comparator for pair
        auto it = upper_bound(pairs.begin(), pairs.end(), make_pair(timestamp, ""),
            [](const pair<int, string>& val, const pair<int, string>& elem) {
                return val.first < elem.first;
            });

        // যদি পয়েন্টারটি একদম শুরুতে থাকে, মানে এর চেয়ে ছোট কোনো টাইমস্ট্যাম্প নেই
        if (it == pairs.begin()) {
            return "";
        }

        // পয়েন্টার ১ ঘর পিছে আনলে কাঙ্ক্ষিত ভ্যালু পাওয়া যাবে
        return prev(it)->second;
    }
};

int main() {
    cout << "--- Time Based Key-Value Store ---" << endl;

    // পলিমরফিক পয়েন্টার দিয়ে ডাটাবেজ ইন্ট্যান্সিয়েশন
    BaseKeyValueStore* db = new TimeMap();

    // ১. "foo" কি-এর জন্য ১ টাইমস্ট্যাম্পে "bar" সেভ করা হলো
    db->set("foo", "bar", 1);
    
    cout << "Get foo at time 1: " << db->get("foo", 1) << " (Expected: bar)" << endl;
    cout << "Get foo at time 3: " << db->get("foo", 3) << " (Expected: bar)" << endl; // টাইম ৩ এ সর্বশেষ ভ্যালু bar ছিল

    // ২. "foo" কি-এর জন্য ৪ টাইমস্ট্যাম্পে "bar2" সেভ করা হলো
    db->set("foo", "bar2", 4);
    
    cout << "Get foo at time 4: " << db->get("foo", 4) << " (Expected: bar2)" << endl;
    cout << "Get foo at time 5: " << db->get("foo", 5) << " (Expected: bar2)" << endl;
    cout << "Get foo at time 3 again: " << db->get("foo", 3) << " (Expected: bar)" << endl; // টাইম ৩ এ ভ্যালু bar ই ছিল

    delete db; // মেমরি ক্লিন

    return 0;
}























/**
 * Topic: System Design - LeetCode 981 (Time Based Key-Value Store) using Polymorphism
 * File: 23_Design_Time_Based_Key_Value_Store.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 981 প্রবলেম। এখানে আমাদের এমন একটি Key-Value ডাটাবেজ ডিজাইন করতে হবে যা 
 * টাইমস্ট্যাম্প অনুসারে ভ্যালু সেভ রাখে। অর্থাৎ, একই Key-এর আন্ডারে সময়ের সাথে ভিন্ন ভিন্ন ভ্যালু 
 * স্টোর থাকতে পারে।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `BaseKeyValueStore`: একটি ভার্চুয়াল ইন্টারফেস যা `set` এবং `get` মেথডগুলোর স্ট্যান্ডার্ড ডিফাইন করে।
 * ২. Derived Class `TimeMap`: বেস ইন্টারফেস ইনহেরিট করে বাইনারি সার্চ (upper_bound) ব্যবহার করে 
 *    টাইমস্ট্যাম্প অনুযায়ী সঠিক ভ্যালু রিট্রিভ করার লজিক ইমপ্লিমেন্ট করবে।
 */
