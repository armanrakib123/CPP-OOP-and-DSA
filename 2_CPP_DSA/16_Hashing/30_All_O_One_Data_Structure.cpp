#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <list>

using namespace std;


class AllOne {
private:
    struct Bucket {
        int count;
        unordered_set<string> keys;
        Bucket(int c) : count(c) {}
    };
    
    list<Bucket> buckets; // DLL of buckets
    unordered_map<string, list<Bucket>::iterator> keyToBucket; // Hash Map

public:
    AllOne() {
    }
    
    void inc(string key) {
        if (keyToBucket.find(key) == keyToBucket.end()) {
            // যদি Key না থাকে, তবে তার কাউন্ট 1 হবে
            if (buckets.empty() || buckets.front().count != 1) {
                // শুরুতে count 1 এর বাকেট না থাকলে তৈরি করো
                buckets.push_front(Bucket(1));
            }
            buckets.front().keys.insert(key);
            keyToBucket[key] = buckets.begin();
        } 
        else {
            // যদি Key আগে থেকেই থাকে
            auto currentBucket = keyToBucket[key];
            auto nextBucket = next(currentBucket);
            int newCount = currentBucket->count + 1;
            
            // যদি পরের বাকেট না থাকে বা তার কাউন্ট (বর্তমান + 1) না হয়, তবে নতুন বাকেট তৈরি করো
            if (nextBucket == buckets.end() || nextBucket->count != newCount) {
                nextBucket = buckets.insert(nextBucket, Bucket(newCount));
            }
            
            // Key কে নতুন বাকেটে ট্রান্সফার করো
            nextBucket->keys.insert(key);
            keyToBucket[key] = nextBucket;
            
            // পুরনো বাকেট থেকে মুছে ফেলো, যদি খালি হয় তবে বাকেটটিই মুছে ফেলো
            currentBucket->keys.erase(key);
            if (currentBucket->keys.empty()) {
                buckets.erase(currentBucket);
            }
        }
    }
    
    void dec(string key) {
        if (keyToBucket.find(key) == keyToBucket.end()) return;
        
        auto currentBucket = keyToBucket[key];
        
        if (currentBucket->count == 1) {
            // কাউন্ট 1 হলে পুরো মুছে যাবে
            keyToBucket.erase(key);
        } 
        else {
            auto prevBucket = prev(currentBucket);
            int newCount = currentBucket->count - 1;
            
            // যদি আগের বাকেট না থাকে বা তার কাউন্ট (বর্তমান - 1) না হয়
            if (currentBucket == buckets.begin() || prevBucket->count != newCount) {
                prevBucket = buckets.insert(currentBucket, Bucket(newCount));
            }
            
            // Key কে আগের বাকেটে ট্রান্সফার করো
            prevBucket->keys.insert(key);
            keyToBucket[key] = prevBucket;
        }
        
        // পুরনো বাকেট থেকে মুছে ফেলো
        currentBucket->keys.erase(key);
        if (currentBucket->keys.empty()) {
            buckets.erase(currentBucket);
        }
    }
    
    string getMaxKey() {
        if (buckets.empty()) return "";
        return *(buckets.back().keys.begin()); // শেষের বাকেট (Max Count)
    }
    
    string getMinKey() {
        if (buckets.empty()) return "";
        return *(buckets.front().keys.begin()); // প্রথম বাকেট (Min Count)
    }
};

int main() {
    AllOne* obj = new AllOne();
    obj->inc("hello");
    obj->inc("hello");
    cout << "Max: " << obj->getMaxKey() << endl; // Output: hello
    cout << "Min: " << obj->getMinKey() << endl; // Output: hello
    obj->inc("leetcode");
    cout << "Max: " << obj->getMaxKey() << endl; // Output: hello
    cout << "Min: " << obj->getMinKey() << endl; // Output: leetcode
    obj->dec("hello");
    obj->dec("hello");
    cout << "Max after dec: " << obj->getMaxKey() << endl; // Output: leetcode
    
    delete obj;
    return 0;
}
































/*
 * Problem: 432. All O`one Data Structure (LeetCode Hard) - **FAANG Advanced Design**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এমন একটি ডেটা স্ট্রাকচার বানাতে হবে যা নিচের কাজগুলো O(1) সময়ে করতে পারে:
 * 1. `inc(key)`: কী এর কাউন্ট 1 বাড়াবে। (না থাকলে 1 দিয়ে তৈরি করবে)।
 * 2. `dec(key)`: কী এর কাউন্ট 1 কমাবে। (কাউন্ট 0 হলে মুছে ফেলবে)।
 * 3. `getMaxKey()`: সর্বোচ্চ কাউন্ট বিশিষ্ট যেকোনো একটি কী রিটার্ন করবে।
 * 4. `getMinKey()`: সর্বনিম্ন কাউন্ট বিশিষ্ট যেকোনো একটি কী রিটার্ন করবে।
 * 
 * Optimal Approach (Doubly Linked List of Sets + Hash Map):
 * এটি LRU Cache এবং LFU Cache এর একটি চমৎকার সংমিশ্রণ।
 * 1. আমরা একটি Doubly Linked List (DLL) নেব। 
 *    DLL এর প্রতিটি নোড একটি নির্দিষ্ট `count` (ফ্রিকোয়েন্সি) নির্দেশ করবে। 
 *    ওই নোডের ভেতরে একটি `unordered_set` থাকবে, যেখানে ওই নির্দিষ্ট কাউন্টের সবগুলো Key থাকবে।
 * 2. DLL টি কাউন্ট অনুযায়ী সর্টেড থাকবে (ছোট থেকে বড়)।
 *    - `head` এর কাছের নোডগুলো হবে Min Count (getMinKey)।
 *    - `tail` এর কাছের নোডগুলো হবে Max Count (getMaxKey)।
 * 3. একটি Hash Map `keyToNode` রাখব: `{key : Iterator to DLL Node}`। 
 *    যাতে আমরা O(1) সময়ে বুঝতে পারি একটি Key বর্তমানে কোন নোডে (কাউন্টে) আছে।
 * 
 * Inc/Dec লজিক:
 * - `inc` এর সময়, নোডটি বর্তমান ব্লক থেকে ডিলিট হয়ে তার সামনের ব্লকে (count+1) চলে যাবে।
 * - `dec` এর সময়, নোডটি পেছনের ব্লকে (count-1) চলে যাবে।
 * - যদি `count+1` বা `count-1` এর জন্য কোনো ব্লক না থাকে, তবে আমরা নতুন একটি ব্লক (নোড) ইনসার্ট করব।
 * 
 * Time Complexity: O(1) for all operations.
 * Space Complexity: O(N) - যেখানে N হলো ইউনিক কী এর সংখ্যা।
 */