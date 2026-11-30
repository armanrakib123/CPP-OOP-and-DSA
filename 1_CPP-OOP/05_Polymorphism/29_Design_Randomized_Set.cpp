#include <iostream>
#include <vector>
#include <unordered_map>
#include <cstdlib> // rand() এর জন্য

using namespace std;

// ১. Base Interface
class IRandomizedCollection {
public:
    virtual bool insert(int val) = 0;
    virtual bool remove(int val) = 0;
    virtual int getRandom() = 0;
    virtual ~IRandomizedCollection() {}
};

// ২. Concrete Implementation for O(1) Set
class RandomizedSet : public IRandomizedCollection {
private:
    vector<int> nums;                  // ডেটা স্টোর করার জন্য
    unordered_map<int, int> valToIndex; // Value -> Index ম্যাপ করার জন্য

public:
    RandomizedSet() {
        srand(time(NULL)); // রেন্ডম নাম্বার জেনারেটরের সীড সেট করা
    }

    // O(1) Time
    bool insert(int val) override {
        // যদি ভ্যালুটি আগে থেকেই থাকে, তবে ইনসার্ট করা যাবে না
        if (valToIndex.find(val) != valToIndex.end()) {
            return false;
        }

        // ভেক্টরের শেষে ডেটা যোগ করা এবং ম্যাপে ইনডেক্স সেভ করা
        nums.push_back(val);
        valToIndex[val] = nums.size() - 1;
        
        cout << "[Insert] Added " << val << " to set." << endl;
        return true;
    }

    // O(1) Time
    bool remove(int val) override {
        // যদি ভ্যালুটি না থাকে, তবে রিমুভ করা যাবে না
        if (valToIndex.find(val) == valToIndex.end()) {
            return false;
        }

        // যে ভ্যালুটি মুছতে চাই, তার ইনডেক্স বের করা
        int targetIndex = valToIndex[val];
        
        // ভেক্টরের একদম শেষের ভ্যালুটিকে মুছে ফেলা ভ্যালুর জায়গায় বসিয়ে দেওয়া (Swapping)
        int lastVal = nums.back();
        nums[targetIndex] = lastVal;
        valToIndex[lastVal] = targetIndex; // ম্যাপে ইনডেক্স আপডেট করা

        // এখন ভেক্টরের শেষের জায়গাটি খালি করে দেওয়া
        nums.pop_back();
        valToIndex.erase(val); // ম্যাপ থেকে ডিলিট করা

        cout << "[Remove] Removed " << val << " from set." << endl;
        return true;
    }

    // O(1) Time
    int getRandom() override {
        if (nums.empty()) return -1;
        
        // ০ থেকে সাইজ-১ এর মধ্যে একটি রেন্ডম ইনডেক্স জেনারেট করা
        int randomIndex = rand() % nums.size();
        return nums[randomIndex];
    }
};

int main() {
    cout << "--- Insert Delete GetRandom O(1) ---" << endl;

    // পলিমরফিক পয়েন্টার
    IRandomizedCollection* randomSet = new RandomizedSet();

    randomSet->insert(10);
    randomSet->insert(20);
    randomSet->insert(30);
    
    // 10 আগে থেকেই আছে, তাই ইনসার্ট ফেইল হবে
    bool isInserted = randomSet->insert(10); 
    cout << "Insert 10 again? " << (isInserted ? "Yes" : "No") << endl;

    // রেন্ডম ভ্যালু ফেচ করা
    cout << "Random Value: " << randomSet->getRandom() << endl;

    // 20 রিমুভ করা
    randomSet->remove(20);
    
    // আবার রেন্ডম ভ্যালু ফেচ করা (এখন শুধু 10 এবং 30 আছে)
    cout << "Random Value after removal: " << randomSet->getRandom() << endl;

    delete randomSet;
    return 0;
}
























/**
 * Topic: System Design - LeetCode 380 (Insert Delete GetRandom O(1)) using Polymorphism
 * File: 29_Design_Randomized_Set.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 380 প্রবলেম। একটি ডেটা স্ট্রাকচার ডিজাইন করতে হবে যেখানে ডেটা ইনসার্ট, 
 * ডিলিট এবং রেন্ডমলি একটি ডেটা ফেচ করা—এই ৩টি অপারেশনই O(1) (গড়) টাইমে সম্পন্ন হয়।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `IRandomizedCollection`: পলিমরফিক ইন্টারফেস ডিফাইন করবে।
 * ২. Derived Class `RandomizedSet`: একটি `vector` (O(1) রেন্ডম এক্সেসের জন্য) এবং একটি 
 *    `unordered_map` (ভ্যালুগুলো ভেক্টরের কোন ইনডেক্সে আছে তা মনে রাখার জন্য) ব্যবহার করবে। 
 *    ডিলিট করার সময় ভেক্টরের শেষের এলিমেন্টটিকে ডিলিট করা এলিমেন্টের জায়গায় এনে পপ (pop) 
 *    করা হবে, যেন ডিলিট অপারেশন O(1) টাইমে হয়।
 */