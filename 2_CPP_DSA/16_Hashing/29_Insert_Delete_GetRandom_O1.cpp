#include <iostream>
#include <vector>
#include <unordered_map>
#include <cstdlib> // for rand()

using namespace std;


class RandomizedSet {
private:
    vector<int> nums;
    unordered_map<int, int> valToIndex;

public:
    RandomizedSet() {
    }
    
    bool insert(int val) {
        if (valToIndex.find(val) != valToIndex.end()) {
            return false; // আগে থেকেই আছে
        }
        // Vector এর শেষে পুশ এবং ম্যাপে ইনডেক্স সেভ
        nums.push_back(val);
        valToIndex[val] = nums.size() - 1;
        return true;
    }
    
    bool remove(int val) {
        if (valToIndex.find(val) == valToIndex.end()) {
            return false; // নেই
        }
        
        // Swap and Pop ট্রিক
        int last_element = nums.back();       // শেষের উপাদান
        int idx_to_remove = valToIndex[val];  // ডিলিট করতে চাওয়া উপাদানের ইনডেক্স
        
        // ডিলিট করতে চাওয়া জায়গায় শেষের উপাদানটি বসিয়ে দাও
        nums[idx_to_remove] = last_element;
        // ম্যাপে শেষের উপাদানের নতুন ইনডেক্স আপডেট করো
        valToIndex[last_element] = idx_to_remove;
        
        // এবার ভেক্টর এবং ম্যাপ থেকে ভ্যালুটি মুছে ফেলো
        nums.pop_back();
        valToIndex.erase(val);
        
        return true;
    }
    
    int getRandom() {
        int random_index = rand() % nums.size();
        return nums[random_index];
    }
};

int main() {
    RandomizedSet* obj = new RandomizedSet();
    cout << "Insert 1: " << (obj->insert(1) ? "True" : "False") << endl; // True
    cout << "Remove 2: " << (obj->remove(2) ? "True" : "False") << endl; // False
    cout << "Insert 2: " << (obj->insert(2) ? "True" : "False") << endl; // True
    cout << "Random: " << obj->getRandom() << endl; // 1 or 2
    cout << "Remove 1: " << (obj->remove(1) ? "True" : "False") << endl; // True
    cout << "Insert 2: " << (obj->insert(2) ? "True" : "False") << endl; // False
    cout << "Random: " << obj->getRandom() << endl; // 2
    
    delete obj;
    return 0;
}




















/*
 * Problem: 380. Insert Delete GetRandom O(1) (LeetCode Medium) - **FAANG Array + Hash Map**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনাকে এমন একটি ডেটা স্ট্রাকচার বানাতে হবে যা তিনটি কাজ O(1) সময়ে করতে পারে:
 * ১. `insert(val)`
 * ২. `remove(val)`
 * ৩. `getRandom()` (সবগুলো উপাদানের আসার সম্ভাবনা সমান হতে হবে)।
 * 
 * Optimal Approach (Vector + Hash Map):
 * - Hash Map দিয়ে O(1) এ insert, remove এবং search করা যায়। 
 *   কিন্তু Hash Map থেকে `getRandom` O(1) এ করা যায় না, কারণ এতে রেন্ডম অ্যাক্সেস (index-based) নেই।
 * - Array/Vector দিয়ে O(1) এ `getRandom` এবং `insert` (শেষে পুশ) করা যায়।
 *   কিন্তু Array থেকে মাঝের কোনো উপাদান মুছতে O(N) সময় লাগে (শিফটিং এর কারণে)।
 * 
 * সমাধান: আমরা দুটোরই মিশ্রণ ব্যবহার করব!
 * ১. একটি Vector `nums` রাখব ডেটাগুলো স্টোর করার জন্য (যাতে `nums[rand() % size]` দিয়ে O(1) এ রেন্ডম পাই)।
 * ২. একটি Hash Map `valToIndex` রাখব: `{value : index_in_vector}` (যাতে O(1) এ ভ্যালুর ইনডেক্স পাই)।
 * ৩. `remove` করার ট্রিক (Swap and Pop): 
 *    মাঝের কোনো উপাদান মুছতে হলে আমরা তাকে Vector এর **একেবারে শেষের উপাদানের সাথে সোয়াপ (swap)** করে দেব।
 *    এরপর শেষের উপাদানটি `pop_back()` করে দেব! এতে কোনো শিফটিং দরকার হবে না, O(1) এ ডিলিট হয়ে যাবে! 
 *    (অবশ্যই ম্যাপে ইনডেক্সগুলো আপডেট করতে হবে)।
 * 
 * Time Complexity: O(1) for all operations.
 * Space Complexity: O(N)
 */