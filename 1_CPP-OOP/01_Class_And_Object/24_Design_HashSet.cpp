#include <iostream>
#include <vector>
#include <list>
#include <algorithm>

using namespace std;

class MyHashSet {
private:
    int numBuckets;
    // buckets হলো lists এর একটি ভেক্টর। vector<list<int>> 
    vector<list<int>> buckets;

    // প্রাইভেট হ্যাশ ফাংশন
    int getHash(int key) {
        return key % numBuckets;
    }

public:
    MyHashSet() {
        numBuckets = 769; // প্রাইম নম্বর যা কোলিশন কমায়
        buckets.resize(numBuckets);
    }

    // অ্যাড করা
    void add(int key) {
        int hashIndex = getHash(key);
        // যদি কি-টি আগে থেকেই লিস্টে না থাকে, তবেই অ্যাড করব (HashSet ডুপ্লিকেট এলাও করে না)
        auto &bucketList = buckets[hashIndex];
        auto it = find(bucketList.begin(), bucketList.end(), key);
        if (it == bucketList.end()) {
            bucketList.push_back(key);
        }
    }

    // রিমুভ করা
    void remove(int key) {
        int hashIndex = getHash(key);
        auto &bucketList = buckets[hashIndex];
        auto it = find(bucketList.begin(), bucketList.end(), key);
        if (it != bucketList.end()) {
            bucketList.erase(it); // লিস্ট থেকে কি-টি মুছে ফেলা হলো
        }
    }

    // চেক করা (খুঁজে পাওয়া যায় কিনা)
    bool contains(int key) {
        int hashIndex = getHash(key);
        auto &bucketList = buckets[hashIndex];
        auto it = find(bucketList.begin(), bucketList.end(), key);
        return it != bucketList.end(); // পাওয়া গেলে true, নতুবা false
    }
};

int main() {
    MyHashSet hashSet;

    cout << "Adding keys 1 and 2..." << endl;
    hashSet.add(1);
    hashSet.add(2);

    cout << "Contains 1? : " << (hashSet.contains(1) ? "Yes (True)" : "No (False)") << endl;
    cout << "Contains 3? : " << (hashSet.contains(3) ? "Yes (True)" : "No (False)") << endl;

    cout << "\nAdding 2 again (duplicate check)..." << endl;
    hashSet.add(2);

    cout << "\nRemoving key 2..." << endl;
    hashSet.remove(2);

    cout << "Contains 2? : " << (hashSet.contains(2) ? "Yes (True)" : "No (False)") << endl;

    return 0;
}






























/**
 * Topic: Class Design - LeetCode 705 (Design HashSet)
 * File: 24_Design_HashSet.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা কোনো বিল্ট-ইন লাইব্রেরি (যেমন- std::unordered_set) ব্যবহার না করে নিজস্ব 'HashSet' তৈরি করব।
 * 
 * ইন্টারভিউতে ভুলেও বড় আকারের (১০,০০,০০১ সাইজের) একটি বুলিয়ান অ্যারে বানাবেন না। এটি অত্যন্ত মেমরি অপচয়কারী এবং ইন্টারভিউয়াররা এটি রিজেক্ট করে।
 * 
 * FAANG Standard Chaining Approach (সংঘর্ষ বা কোলিশন এড়ানো):
 * ১. আমরা একটি বড় প্রাইম নম্বর (যেমন- 769) সাইজের বালতি (Buckets) বা স্লট নেব। প্রাইম নম্বর নিলে হ্যাশ ভ্যালু সমানভাবে ডিস্ট্রিবিউট হয়।
 * ২. প্রতিটি বালতি হবে একটি লিঙ্কড লিস্ট (`std::list<int>`)। একে Chaining বলা হয়।
 * ৩. হ্যাশ ফাংশন: `hash(key) = key % 769`
 * ৪. কোলিশন হলে (একই হ্যাশে একাধিক কি আসলে), তারা ওই নির্দিষ্ট ইনডেক্সের লিঙ্কড লিস্টের পেছনে যুক্ত হবে।
 */