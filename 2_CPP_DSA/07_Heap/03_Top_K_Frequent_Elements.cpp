#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>

using namespace std;


class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freqMap;
        // ১. ফ্রিকোয়েন্সি কাউন্ট করা
        for (int num : nums) {
            freqMap[num]++;
        }
        
        // ২. মিন-হিপ ডিক্লেয়ার করা: {frequency, number}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        
        for (auto& entry : freqMap) {
            minHeap.push({entry.second, entry.first}); // {ফ্রিকোয়েন্সি, মান}
            
            // সাইজ K এর বেশি হলে ছোট ফ্রিকোয়েন্সি বাদ দেওয়া
            if (minHeap.size() > k) {
                minHeap.pop();
            }
        }
        
        // ৩. রেজাল্ট ভেক্টরে মানগুলো নেওয়া
        vector<int> result;
        while (!minHeap.empty()) {
            result.push_back(minHeap.top().second);
            minHeap.pop();
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {1, 1, 1, 2, 2, 3};
    int k = 2;
    vector<int> res = sol.topKFrequent(nums, k);
    
    cout << "Top " << k << " frequent elements: ";
    for (int num : res) {
        cout << num << " ";
    }
    cout << endl;
    // Output: 2 1 (অর্ডার ম্যাটার করে না)
    return 0;
}























/*
 * Problem: 347. Top K Frequent Elements (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে। আমাদের সেই K টি উপাদান খুঁজে বের করতে হবে যেগুলো অ্যারেতে সবচেয়ে বেশিবার এসেছে (highest frequency)।
 * 
 * Optimal Approach (Hash Map + Min-Heap):
 * ১. প্রথমে একটি Hash Map ব্যবহার করে প্রতিটি উপাদানের ফ্রিকোয়েন্সি (count) গুনে নেব। O(N) সময় লাগবে।
 * ২. এরপর একটি Min-Heap (priority queue) তৈরি করব যা পেয়ার `{frequency, element}` ধারণ করবে।
 * ৩. ম্যাপের প্রতিটি উপাদানের ফ্রিকোয়েন্সি হিপে প্রবেশ করাব। 
 * ৪. যখনই হিপের সাইজ K এর চেয়ে বড় হবে, আমরা সবচেয়ে ছোট ফ্রিকোয়েন্সি (top) পপ করে দেব।
 * ৫. ফলে হিপে শুধু সবচেয়ে বড় K টি ফ্রিকোয়েন্সিওয়ালা উপাদান থেকে যাবে।
 * 
 * Time Complexity: O(N log K) - ম্যাপ ট্রাভার্স করতে O(N) এবং প্রতিবার হিপে ইনসার্ট করতে log K।
 * Space Complexity: O(N) - Hash Map এর জন্য O(N) এবং Heap এর জন্য O(K)।
 */