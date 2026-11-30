#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>

using namespace std;


class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        // ১. ফ্রিকোয়েন্সি ম্যাপ
        unordered_map<int, int> count;
        for (int num : nums) {
            count[num]++;
        }
        
        // ২. Min-Heap: pair<frequency, element>
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        
        for (auto& entry : count) {
            minHeap.push({entry.second, entry.first});
            
            // হিপের সাইজ k এ রাখা
            if (minHeap.size() > k) {
                minHeap.pop();
            }
        }
        
        // ৩. রেজাল্ট বের করা
        vector<int> result;
        while (!minHeap.empty()) {
            result.push_back(minHeap.top().second); // element পুশ করা
            minHeap.pop();
        }
        
        return result;
    }
};

int main() {
    vector<int> nums = {1, 1, 1, 2, 2, 3};
    int k = 2;
    
    Solution sol;
    vector<int> res = sol.topKFrequent(nums, k);
    
    cout << "Top " << k << " frequent elements: ";
    for (int num : res) cout << num << " ";
    cout << endl;
    // Output: 2 1 (অর্ডার মেটার করে না)
    
    return 0;
}























/*
 * Problem: 347. Top K Frequent Elements (LeetCode Medium) - **FAANG Bucket Sort / Heap**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে থেকে সবচেয়ে বেশিবার এসেছে (top frequent) এমন `k` টি উপাদান বের করতে হবে।
 * 
 * Optimal Approach (Min-Heap / Priority Queue):
 * ১. প্রথমে একটি HashMap দিয়ে প্রতিটি উপাদানের ফ্রিকোয়েন্সি বের করব।
 * ২. একটি Min-Heap (size k) নেব। হিপে আমরা `{frequency, element}` পেয়ার হিসেবে পুশ করব।
 * ৩. যেহেতু Min-Heap, তাই যার ফ্রিকোয়েন্সি সবচেয়ে কম সে রুটে থাকবে।
 * ৪. হিপের সাইজ `k` এর বেশি হলে, আমরা `pop()` করব (অর্থাৎ কম ফ্রিকোয়েন্সির উপাদানটি বের করে দেব)।
 * ৫. লুপ শেষে হিপে থাকা উপাদানগুলোই হবে Top K frequent elements।
 * 
 * Time Complexity: O(N log K)
 * Space Complexity: O(N) (ম্যাপের জন্য) + O(K) (হিপের জন্য)
 */