#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <cstdlib>

using namespace std;

// ১. Base Interface
class IMultiRandomizedCollection {
public:
    virtual bool insert(int val) = 0;
    virtual bool remove(int val) = 0;
    virtual int getRandom() = 0;
    virtual ~IMultiRandomizedCollection() {}
};

// ২. Concrete Implementation for O(1) Collection (Duplicates Allowed)
class RandomizedCollection : public IMultiRandomizedCollection {
private:
    vector<int> nums; 
    
    // Value -> Set of Indexes
    // যেহেতু একই ভ্যালু একাধিকবার থাকতে পারে, তাই একটি সেটের মধ্যে সব ইনডেক্স রাখা হবে।
    unordered_map<int, unordered_set<int>> valToIndices;

public:
    RandomizedCollection() {
        srand(time(NULL));
    }

    // O(1) Time
    bool insert(int val) override {
        // যদি ভ্যালুটি আগে থেকে না থাকে তবে true রিটার্ন করতে হবে
        bool notPresent = valToIndices.find(val) == valToIndices.end() || valToIndices[val].empty();
        
        nums.push_back(val);
        // ম্যাপের সেটের মধ্যে ভেক্টরের বর্তমান ইনডেক্সটি যোগ করা হলো
        valToIndices[val].insert(nums.size() - 1);
        
        cout << "[Insert] Added " << val << " to collection." << endl;
        return notPresent;
    }

    // O(1) Time
    bool remove(int val) override {
        // যদি ভ্যালুটি না থাকে, তবে રিমুভ করা যাবে না
        if (valToIndices.find(val) == valToIndices.end() || valToIndices[val].empty()) {
            return false;
        }

        // যে ভ্যালুটি মুছতে চাই, তার যেকোনো একটি ইনডেক্স বের করা
        int targetIndex = *valToIndices[val].begin();
        valToIndices[val].erase(targetIndex); // সেট থেকে ওই ইনডেক্সটি ডিলিট করা

        // ভেক্টরের একদম শেষের ভ্যালুটিকে মুছে ফেলা ভ্যালুর জায়গায় বসিয়ে দেওয়া (Swapping)
        int lastVal = nums.back();
        int lastIndex = nums.size() - 1;

        // যদি টার্গেট ইনডেক্স শেষের ইনডেক্স না হয়, তবেই সোয়াপ করব
        if (targetIndex != lastIndex) {
            nums[targetIndex] = lastVal;
            // ম্যাপে শেষের ভ্যালুর ইনডেক্সটি আপডেট করে টার্গেট ইনডেক্স করা
            valToIndices[lastVal].erase(lastIndex);
            valToIndices[lastVal].insert(targetIndex);
        }

        // ভেক্টরের শেষের জায়গাটি খালি করে দেওয়া
        nums.pop_back();

        cout << "[Remove] Removed one instance of " << val << " from collection." << endl;
        return true;
    }

    // O(1) Time
    int getRandom() override {
        if (nums.empty()) return -1;
        
        int randomIndex = rand() % nums.size();
        return nums[randomIndex];
    }
};

int main() {
    cout << "--- Insert Delete GetRandom O(1) (Duplicates Allowed) ---" << endl;

    // পলিমরফিক পয়েন্টার
    IMultiRandomizedCollection* collection = new RandomizedCollection();

    collection->insert(10);
    collection->insert(10); // Duplicate allowed
    collection->insert(20);
    
    // রেন্ডম ভ্যালু ফেচ করা (10 ফেচ হওয়ার প্রোবাবিলিটি বেশি কারণ এটি ২ বার আছে)
    cout << "Random Value: " << collection->getRandom() << endl;
    cout << "Random Value: " << collection->getRandom() << endl;

    // 10 এর একটি ইনস্ট্যান্স রিমুভ করা
    collection->remove(10);
    
    cout << "Random Value after one '10' removed: " << collection->getRandom() << endl;

    delete collection;
    return 0;
}





























/**
 * Topic: System Design - LeetCode 381 (Insert Delete GetRandom O(1) - Duplicates allowed)
 * File: 30_Design_Randomized_Collection.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 381 প্রবলেম। আগের প্রবলেমটির (LeetCode 380) মতোই, কিন্তু এখানে আমরা একই ডেটা 
 * একাধিকবার (Duplicates) ইনসার্ট করতে পারব। রেন্ডম ডেটা ফেচ করার সময় ডেটার ফ্রিকোয়েন্সি 
 * অনুযায়ী ফেচ হওয়ার প্রোবাবিলিটি বেশি থাকবে।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `IMultiRandomizedCollection`: পলিমরফিক ইন্টারফেস ডিফাইন করবে।
 * ২. Derived Class `RandomizedCollection`: একটি `vector` (ডেটা রাখার জন্য) এবং একটি 
 *    `unordered_map<int, unordered_set<int>>` (ভ্যালুগুলো ভেক্টরের কোন কোন ইনডেক্সে আছে 
 *    তা মনে রাখার জন্য) ব্যবহার করবে।
 */