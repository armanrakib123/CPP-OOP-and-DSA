#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

// ১. Abstract Cache Interface
class ICache {
public:
    virtual void put(string key, string value) = 0;
    virtual string get(string key) = 0;
    virtual ~ICache() {}
};

// ২. Concrete Implementation for Local In-Memory Cache
class LocalCache : public ICache {
private:
    unordered_map<string, string> store;

public:
    void put(string key, string value) override {
        store[key] = value;
        cout << "[LocalCache] Stored data in local RAM (Map) for key: " << key << endl;
    }

    string get(string key) override {
        if (store.find(key) != store.end()) {
            cout << "[LocalCache] Cache HIT! Retrieved from local RAM." << endl;
            return store[key];
        }
        cout << "[LocalCache] Cache MISS!" << endl;
        return "";
    }
};

// ৩. Concrete Implementation for Redis Remote Cache
class RedisCache : public ICache {
public:
    void put(string key, string value) override {
        cout << "[RedisCache] Executing -> SET " << key << " '" << value << "' via TCP Socket." << endl;
    }

    string get(string key) override {
        cout << "[RedisCache] Executing -> GET " << key << " via TCP Socket." << endl;
        // সিমুলেশন হিসেবে একটি ভ্যালু রিটার্ন করা হচ্ছে
        return "Dummy_Redis_Data"; 
    }
};

// ক্লায়েন্ট ফাংশন
void fetchUserProfile(ICache* cache, string userId) {
    cout << "\nFetching profile for User ID: " << userId << "..." << endl;
    
    string data = cache->get(userId);
    
    if (data == "") {
        cout << "Data not found in cache. Fetching from Main Database..." << endl;
        // ডেটাবেজ থেকে এনে ক্যাশে সেভ করা হলো
        cache->put(userId, "{name: 'John', age: 30}");
    }
}

int main() {
    cout << "--- Abstract Cache Engine ---" << endl;

    // টেস্টিংয়ের সময় Local Cache ব্যবহার
    cout << "\n--- Using Local Cache ---" << endl;
    ICache* local = new LocalCache();
    fetchUserProfile(local, "U1001");
    fetchUserProfile(local, "U1001"); // দ্বিতীয়বার Cache HIT হবে

    // প্রোডাকশনে Redis Cache ব্যবহার
    cout << "\n--- Using Redis Distributed Cache ---" << endl;
    ICache* redis = new RedisCache();
    fetchUserProfile(redis, "U2005");

    delete local;
    delete redis;

    return 0;
}
























/**
 * Topic: Abstract Cache System (Local vs Redis)
 * File: 07_Abstract_Cache.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো হাই-পারফরম্যান্স সিস্টেমে ডেটাবেজের লোড কমাতে ক্যাশিং (Caching) ব্যবহার করা হয়। 
 * ক্যাশিং লেয়ারটিকে অ্যাবস্ট্রাক্ট রাখলে ভবিষ্যতে Local Memory থেকে Redis বা Memcached এ শিফট 
 * করা খুব সহজ হয়।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `ICache`: ক্যাশে ডেটা রাখা (put) এবং বের করার (get) পলিমরফিক ইন্টারফেস।
 * ২. `LocalCache` ও `RedisCache`: এরা ইন্টারফেসটিকে ইনহেরিট করে নিজস্ব আন্ডারলাইং স্টোরেজ 
 *    লজিক ইমপ্লিমেন্ট করবে।
 */