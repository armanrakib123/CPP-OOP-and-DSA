#include <iostream>
#include <vector>
#include <list>

using namespace std;


class MyHashMap {
private:
    struct Node {
        int key;
        int val;
        Node(int k, int v) : key(k), val(v) {}
    };
    
    // 1000 সাইজের বাকেট (Buckets)
    static const int SIZE = 1000;
    vector<list<Node>> buckets;
    
    int getHash(int key) {
        return key % SIZE;
    }

public:
    MyHashMap() {
        buckets.resize(SIZE);
    }
    
    void put(int key, int value) {
        int hash = getHash(key);
        // লিস্টে খোঁজা
        for (auto& node : buckets[hash]) {
            if (node.key == key) {
                node.val = value; // আপডেট
                return;
            }
        }
        // না পেলে নতুন নোড ইনসার্ট
        buckets[hash].push_back(Node(key, value));
    }
    
    int get(int key) {
        int hash = getHash(key);
        for (auto& node : buckets[hash]) {
            if (node.key == key) {
                return node.val;
            }
        }
        return -1; // না পাওয়া গেলে
    }
    
    void remove(int key) {
        int hash = getHash(key);
        for (auto it = buckets[hash].begin(); it != buckets[hash].end(); ++it) {
            if (it->key == key) {
                buckets[hash].erase(it); // ডিলিট
                return;
            }
        }
    }
};

int main() {
    MyHashMap* obj = new MyHashMap();
    obj->put(1, 1);
    obj->put(2, 2);
    cout << "Get 1: " << obj->get(1) << endl; // Output: 1
    cout << "Get 3: " << obj->get(3) << endl; // Output: -1
    obj->put(2, 10);
    cout << "Get 2 after update: " << obj->get(2) << endl; // Output: 10
    obj->remove(2);
    cout << "Get 2 after remove: " << obj->get(2) << endl; // Output: -1
    
    delete obj;
    return 0;
}





















/*
 * Problem: 706. Design HashMap (LeetCode Easy) - **FAANG Core Architecture**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনাকে একটি কাস্টম HashMap ডিজাইন করতে হবে (কোনো বিল্ট-ইন লাইব্রেরি ছাড়া)। 
 * HashMap এ `put(key, value)`, `get(key)`, এবং `remove(key)` মেথড থাকবে।
 * 
 * Optimal Approach (Array of Linked Lists / Chaining for Collision Resolution):
 * আমরা একটি বিশাল সাইজের অ্যারে নিতে পারতাম `arr[key] = value`, কিন্তু সেটি মেমরির অপচয় (যদি key 10^6 হয়)। 
 * তাই আমরা একটি নির্দিষ্ট সাইজের (যেমন 1000 বা 10000) অ্যারে নেব এবং Hashing ব্যবহার করব।
 * 
 * ১. Hash Function: `hash = key % SIZE` 
 *    এটি বড় Key কে একটি ছোট ইনডেক্সে কনভার্ট করবে।
 * ২. Collision Resolution: যেহেতু একাধিক Key একই ইনডেক্সে ম্যাপ হতে পারে (Collision), 
 *    তাই আমরা অ্যারের প্রতিটি ইনডেক্সে একটি Linked List (বা C++ এর `std::list`) রাখব। 
 *    దీকে বলা হয় **Chaining**।
 * ৩. `put`: হ্যাশ বের করে নির্দিষ্ট লিস্টে যাব। যদি Key আগে থেকেই থাকে, Value আপডেট করব। না থাকলে শেষে যুক্ত করব।
 * ৪. `get`: হ্যাশ বের করে লিস্টে খুঁজব। পেলে Value, না পেলে -1।
 * ৫. `remove`: হ্যাশ বের করে লিস্ট থেকে Key টি ডিলিট করে দেব।
 * 
 * Time Complexity: O(N/K) - যেখানে N হলো মোট কী এবং K হলো বাকেটের সাইজ। (গড়ে O(1))
 * Space Complexity: O(M) - যেখানে M হলো সেভ করা পেয়ারের সংখ্যা।
 */