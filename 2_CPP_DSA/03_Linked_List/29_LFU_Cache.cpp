#include <iostream>
#include <unordered_map>
#include <list>

using namespace std;

class LFUCache {
private:
    int capacity, minFreq;
    unordered_map<int, pair<int, int>> keyToVal; // key -> {value, freq}
    unordered_map<int, list<int>> freqToList;    // freq -> list of keys (LRU at end)
    unordered_map<int, list<int>::iterator> keyToIter; // key -> pointer in list

public:
    LFUCache(int cap) {
        capacity = cap;
        minFreq = 0;
    }
    
    void updateFreq(int key) {
        int freq = keyToVal[key].second;
        keyToVal[key].second++;
        
        // পুরনো ফ্রিকোয়েন্সি লিস্ট থেকে মুছে ফেলি
        freqToList[freq].erase(keyToIter[key]);
        if (freqToList[freq].empty() && minFreq == freq) {
            minFreq++; // যদি এই ফ্রিকোয়েন্সির আর কেউ না থাকে
        }
        
        // নতুন ফ্রিকোয়েন্সি লিস্টের শুরুতে (front) যোগ করি
        freq++;
        freqToList[freq].push_front(key);
        keyToIter[key] = freqToList[freq].begin();
    }
    
    int get(int key) {
        if (keyToVal.find(key) == keyToVal.end()) return -1;
        
        updateFreq(key); // ব্যবহার হলো তাই ফ্রিকোয়েন্সি বাড়াই
        return keyToVal[key].first;
    }
    
    void put(int key, int value) {
        if (capacity == 0) return;
        
        if (keyToVal.find(key) != keyToVal.end()) {
            keyToVal[key].first = value;
            updateFreq(key);
        } else {
            if (keyToVal.size() == capacity) {
                // সবচেয়ে কম ফ্রিকোয়েন্সির এবং সবচেয়ে পুরনো (লিস্টের শেষে) ডিলিট করি
                int lruKey = freqToList[minFreq].back();
                freqToList[minFreq].pop_back();
                keyToVal.erase(lruKey);
                keyToIter.erase(lruKey);
            }
            // নতুন আইটেম
            minFreq = 1;
            keyToVal[key] = {value, 1};
            freqToList[1].push_front(key);
            keyToIter[key] = freqToList[1].begin();
        }
    }
};

int main() {
    return 0;
}























/*
 * Problem: 460. LFU Cache (LeetCode Hard)
 * 
 * Approach & Intuition:
 * Least Frequently Used (LFU) Cache বানাতে হবে। 
 * যদি ক্যাপাসিটি ফুল হয়, তবে যে আইটেমটি সবচেয়ে কম বার ব্যবহার হয়েছে তাকে ডিলিট করতে হবে। 
 * যদি একাধিক আইটেমের ফ্রিকোয়েন্সি সমান হয়, তবে তাদের মধ্যে যেটি সবচেয়ে পুরনো (LRU) তাকে ডিলিট করতে হবে।
 * 
 * Optimal Approach (Two Hash Maps):
 * ১. `keyToVal`: {key -> {value, frequency}} 
 * ২. `freqToList`: {frequency -> Doubly Linked List of keys} (C++ এর list ব্যবহার করব)
 * ৩. `keyToIter`: {key -> iterator of list} (লিস্ট থেকে O(1) এ মুছতে)
 * 
 * Time Complexity: O(1) for all operations.
 * Space Complexity: O(capacity)
 */