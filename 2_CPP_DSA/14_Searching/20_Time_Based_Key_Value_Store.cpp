#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;


class TimeMap {
private:
    unordered_map<string, vector<pair<int, string>>> store;

public:
    TimeMap() {
    }
    
    void set(string key, string value, int timestamp) {
        store[key].push_back({timestamp, value});
    }
    
    string get(string key, int timestamp) {
        if (store.find(key) == store.end()) {
            return "";
        }
        
        const auto& values = store[key];
        int left = 0;
        int right = values.size() - 1;
        string result = "";
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            
            if (values[mid].first <= timestamp) {
                result = values[mid].second; 
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        
        return result;
    }
};

int main() {
    TimeMap* obj = new TimeMap();
    obj->set("foo", "bar", 1);
    cout << "Get foo at 1: " << obj->get("foo", 1) << endl; // Output: bar
    cout << "Get foo at 3: " << obj->get("foo", 3) << endl; // Output: bar
    obj->set("foo", "bar2", 4);
    cout << "Get foo at 4: " << obj->get("foo", 4) << endl; // Output: bar2
    cout << "Get foo at 5: " << obj->get("foo", 5) << endl; // Output: bar2
    
    delete obj;
    return 0;
}






















/*
 * Problem: 981. Time Based Key-Value Store (LeetCode Medium) - **FAANG System Design**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনাকে একটি কাস্টম ডেটা স্ট্রাকচার ডিজাইন করতে হবে যা একটি `key` এর আন্ডারে একটি `value` এবং `timestamp` স্টোর করতে পারে।
 * যখন কোনো `get(key, timestamp)` কল হবে, তখন আপনাকে ওই `timestamp` এর সমান বা তার চেয়ে ছোট (কিন্তু সবচেয়ে কাছের) 
 * সময়ের `value` রিটার্ন করতে হবে।
 * 
 * Optimal Approach (HashMap + Binary Search):
 * ১. একটি ম্যাপ নেব: `unordered_map<string, vector<pair<int, string>>> store`। 
 *    যেখানে key এর আন্ডারে {timestamp, value} এর একটি ভেক্টর থাকবে।
 * ২. `set()` অপারেশনে: ভেক্টরে পুশ করব। (যেহেতু টাইমস্ট্যাম্পগুলো ইনক্রিজিং অর্ডারে আসে, তাই ভেক্টরটি অটোমেটিক্যালি সর্টেড থাকবে)।
 * ৩. `get()` অপারেশনে: 
 *    - যদি `key` না থাকে, তবে `""` রিটার্ন।
 *    - ভেক্টরটির ওপর বাইনারি সার্চ (বা `upper_bound`) চালাব `target_timestamp` খোঁজার জন্য।
 *    - আমরা চাই সবচেয়ে বড় টাইমস্ট্যাম্প যা `<=` target। 
 *    - বাইনারি সার্চে যদি `mid` এর টাইমস্ট্যাম্প `<= timestamp` হয়, তবে সেটিকে সম্ভাব্য রেজাল্ট হিসেবে ধরে ডানে খুঁজব।
 * 
 * Time Complexity: `set` O(1), `get` O(log N) 
 * Space Complexity: O(N)
 */