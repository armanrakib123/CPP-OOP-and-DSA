#include <iostream>
#include <string>
#include <unordered_map>

// সিমুলেশনের জন্য আমরা ধরে নিচ্ছি ইউজারের দেওয়া একটি গ্লোবাল টাইম ক্লক আছে
// প্রোডাকশনে <chrono> লাইব্রেরি ব্যবহার করা হয়
int globalTimeSeconds = 0;

using namespace std;

// ১. Abstract Interface (ক্লায়েন্টের জন্য)
class ICache {
public:
    virtual void set(string key, int value, int duration) = 0;
    virtual int get(string key) = 0;
    virtual int countActiveKeys() = 0;
    virtual ~ICache() {}
};

// ২. Concrete TTL Cache Implementation
class TTLCache : public ICache {
private:
    // Key -> {Value, ExpiryTime}
    unordered_map<string, pair<int, int>> store;

    // হিডেন মেথড: এক্সপায়ারড কি-গুলো ক্লিন করার জন্য
    void lazyCleanup(string key) {
        if (store.find(key) != store.end()) {
            int expiryTime = store[key].second;
            if (globalTimeSeconds >= expiryTime) {
                store.erase(key); // ডেটা এক্সপায়ার হয়ে গেছে, তাই মুছে ফেললাম
            }
        }
    }

public:
    // O(1) Time
    void set(string key, int value, int duration) override {
        int expiryTime = globalTimeSeconds + duration;
        store[key] = {value, expiryTime};
        cout << "[Cache] Set key: " << key << " = " << value << " (Expires at T=" << expiryTime << ")" << endl;
    }

    // O(1) Time
    int get(string key) override {
        // ডেটা রিটার্ন করার আগে চেক করা হবে সেটি এক্সপায়ার হয়েছে কিনা (Abstraction)
        lazyCleanup(key);

        if (store.find(key) != store.end()) {
            return store[key].first;
        }
        
        return -1; // Not Found or Expired
    }

    // O(N) Time
    int countActiveKeys() override {
        int count = 0;
        // ম্যানুয়ালি সব চেক করে দেখা হচ্ছে (প্রোডাকশনে ব্যাকগ্রাউন্ড থ্রেড ব্যবহার করা হয়)
        for (auto it = store.begin(); it != store.end(); ) {
            if (globalTimeSeconds >= it->second.second) {
                it = store.erase(it); // এক্সপায়ারড ডেটা ডিলিট
            } else {
                count++;
                it++;
            }
        }
        return count;
    }
};

int main() {
    cout << "--- Abstract In-Memory TTL Cache ---" << endl;

    // ক্লায়েন্ট শুধু ইন্টারফেসের সাথে কথা বলবে
    ICache* cache = new TTLCache();

    globalTimeSeconds = 1; // Current Time: 1
    cout << "\n[Time: " << globalTimeSeconds << "]" << endl;
    cache->set("user_id", 100, 3); // T=1 এ রাখলাম, ৩ সেকেন্ড থাকবে, মানে T=4 এ ডিলিট হবে
    cache->set("session", 999, 10); // T=11 এ ডিলিট হবে

    globalTimeSeconds = 2; // Current Time: 2
    cout << "\n[Time: " << globalTimeSeconds << "]" << endl;
    cout << "user_id: " << cache->get("user_id") << " (Expected: 100)" << endl;

    globalTimeSeconds = 4; // Current Time: 4 (user_id expired here!)
    cout << "\n[Time: " << globalTimeSeconds << "]" << endl;
    cout << "user_id: " << cache->get("user_id") << " (Expected: -1 / Expired)" << endl;
    cout << "session: " << cache->get("session") << " (Expected: 999)" << endl;

    cout << "\nTotal Active Keys: " << cache->countActiveKeys() << " (Expected: 1)" << endl;

    delete cache;
    return 0;
}


















/**
 * Topic: System Design - In-Memory TTL Cache (Abstraction)
 * File: 23_Design_In_Memory_Cache.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Redis বা Memcached এর মতো সিস্টেমে একটি Time-To-Live (TTL) ফিচার থাকে। অর্থাৎ, 
 * কোনো ডেটা ইনসার্ট করার পর নির্দিষ্ট সময় পার হয়ে গেলে সেটি স্বয়ংক্রিয়ভাবে মুছে যায়। 
 * অ্যাপ্লিকেশন লেভেলে আমরা শুধু `set()` এবং `get()` কল করি, পেছনের টাইম চেকিং 
 * এবং এক্সপায়ারি (Expiry) লজিকটি অ্যাবস্ট্রাক্ট বা হাইড করা থাকে।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `ICache`: ক্লায়েন্ট ইন্টারফেস।
 * ২. Derived Class `TTLCache`: ভেতরে একটি `unordered_map` মেইনটেইন করে যেখানে 
 *    প্রতিটি ভ্যালুর সাথে তার এক্সপায়ারি টাইমস্ট্যাম্প সেভ করা থাকে। `get()` কল 
 *    করলে আড়ালে টাইম ভেরিফাই করে এক্সপায়ারড ডেটা মুছে দেওয়া হয় (Lazy Eviction)।
 */