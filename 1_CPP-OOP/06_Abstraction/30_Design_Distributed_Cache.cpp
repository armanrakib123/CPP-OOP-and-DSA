#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <functional> // for hash

using namespace std;

// ১. Abstract Interface (ক্লায়েন্টের জন্য)
class IDistributedCache {
public:
    virtual void addServerNode(string serverIp) = 0;
    virtual void put(string key, string value) = 0;
    virtual string get(string key) = 0;
    virtual ~IDistributedCache() {}
};

// ২. Concrete Implementation using Consistent Hashing
class ConsistentHashingCache : public IDistributedCache {
private:
    // Hash Ring: Hash Value -> Server IP (Map অটোমেটিক্যালি সর্টেড থাকে)
    map<size_t, string> hashRing;
    
    // Server IP -> Actual Data Storage
    unordered_map<string, unordered_map<string, string>> serverStorage;

    // হিডেন লজিক: স্ট্রিং থেকে হ্যাশ ভ্যালু তৈরি করা
    size_t hashFunction(string str) {
        return hash<string>{}(str);
    }

    // হিডেন লজিক: রিং থেকে সঠিক সার্ভার খুঁজে বের করা (O(log N) Time)
    string getAssignedServer(string key) {
        if (hashRing.empty()) return "";

        size_t keyHash = hashFunction(key);
        
        // upper_bound দিয়ে খুঁজব এই হ্যাশের ইমিডিয়েট বড় হ্যাশ কোন সার্ভারের
        auto it = hashRing.upper_bound(keyHash);

        // যদি কি-এর হ্যাশ সব সার্ভারের হ্যাশের চেয়ে বড় হয়, তবে রাউন্ড-রবিন করে রিংয়ের প্রথম সার্ভারটি নেব
        if (it == hashRing.end()) {
            return hashRing.begin()->second;
        }

        return it->second;
    }

public:
    ConsistentHashingCache() {}

    void addServerNode(string serverIp) override {
        // একটি সার্ভারের ৩টি ভার্চুয়াল নোড (Virtual Nodes) তৈরি করে রিংয়ে বসাচ্ছি যেন ডিস্ট্রিবিউশন ভালো হয়
        for (int i = 1; i <= 3; i++) {
            string virtualNodeName = serverIp + "_V" + to_string(i);
            size_t nodeHash = hashFunction(virtualNodeName);
            hashRing[nodeHash] = serverIp;
        }
        cout << "[System] Added Cache Server Node: " << serverIp << " (to Hash Ring)" << endl;
    }

    void put(string key, string value) override {
        string targetServer = getAssignedServer(key);
        if (targetServer == "") {
            cout << "[Error] No servers available!" << endl;
            return;
        }

        // সিলেক্টেড সার্ভারে ডেটা স্টোর করা হলো
        serverStorage[targetServer][key] = value;
        cout << "[Client] Put (" << key << ") -> Transparently routed to -> [" << targetServer << "]" << endl;
    }

    string get(string key) override {
        string targetServer = getAssignedServer(key);
        
        if (serverStorage[targetServer].find(key) != serverStorage[targetServer].end()) {
            cout << "[Client] Get (" << key << ") -> Fetched directly from -> [" << targetServer << "]" << endl;
            return serverStorage[targetServer][key];
        }
        
        return "Cache Miss";
    }
};

int main() {
    cout << "--- Abstract Distributed Cache System ---" << endl;

    IDistributedCache* distributedCache = new ConsistentHashingCache();

    // সিস্টেমে ৩টি সার্ভার নোড অ্যাড করা হলো
    distributedCache->addServerNode("192.168.1.10"); // Node A
    distributedCache->addServerNode("192.168.1.20"); // Node B
    distributedCache->addServerNode("192.168.1.30"); // Node C

    cout << "\n--- Adding Data to Cache ---" << endl;
    // ক্লায়েন্ট শুধু put() করবে, ভেতরের হ্যাশিং ইঞ্জিন ঠিক করবে ডেটা কোথায় যাবে
    distributedCache->put("user_101", "Imran");
    distributedCache->put("user_102", "Siam");
    distributedCache->put("user_103", "Karim");
    distributedCache->put("user_104", "Rahim");

    cout << "\n--- Fetching Data from Cache ---" << endl;
    distributedCache->get("user_102");
    distributedCache->get("user_104");

    delete distributedCache;
    return 0;
}




























/**
 * Topic: System Design - Distributed Cache (Consistent Hashing) using Abstraction
 * File: 30_Design_Distributed_Cache.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো বিশাল সিস্টেমে (যেমন Netflix, Facebook) ডেটা একটি মাত্র ক্যাশে (Cache) সার্ভারে 
 * রাখা সম্ভব হয় না। ডেটাগুলোকে একাধিক সার্ভারে ভাগ করে রাখতে হয়। কোন ডেটা কোন সার্ভারে যাবে, 
 * তা নির্ধারণ করার জন্য "Consistent Hashing" নামের একটি অত্যন্ত জটিল অ্যালগরিদম ব্যবহৃত হয়। 
 * 
 * অ্যাবস্ট্রাকশন:
 * ১. Base Class `IDistributedCache`: ইউজারের জন্য শুধু `put()` এবং `get()` মেথড থাকবে।
 * ২. Derived Class `ConsistentHashingCache`: ভেতরে রিং-বেসড (Ring-based) হ্যাশিং করে 
 *    সার্ভার নোড সিলেক্ট করার লজিক হাইড করে রাখবে। ইউজার জানবেই না কোন সার্ভারে ডেটা সেভ হচ্ছে!
 */