#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;


class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        int n = nums.size();
        unordered_map<int, int> countMap;
        
        // ১. ফ্রিকোয়েন্সি কাউন্ট
        for (int num : nums) {
            countMap[num]++;
        }
        
        // ২. বাকেট তৈরি (Index = Frequency, Value = List of elements)
        vector<vector<int>> buckets(n + 1);
        for (auto& entry : countMap) {
            buckets[entry.second].push_back(entry.first);
        }
        
        // ৩. পেছন থেকে (highest frequency) k টি উপাদান বের করা
        vector<int> result;
        for (int i = n; i >= 0 && result.size() < k; i--) {
            for (int num : buckets[i]) {
                result.push_back(num);
                if (result.size() == k) {
                    break;
                }
            }
        }
        
        return result;
    }
};

int main() {
    vector<int> nums = {1, 1, 1, 2, 2, 3};
    int k = 2;
    
    Solution sol;
    vector<int> res = sol.topKFrequent(nums, k);
    
    cout << "Top " << k << " frequent elements (O(N) method): ";
    for (int num : res) cout << num << " ";
    cout << endl;
    // Output: 1 2 (বা 2 1)
    
    return 0;
}























/*
 * Problem: 347. Top K Frequent Elements (LeetCode Medium) - **FAANG Bucket Sort approach**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এই প্রবলেমটি আমরা Heap মডিউলে Min-Heap দিয়ে (O(N log K) সময়ে) সলভ করেছিলাম।
 * কিন্তু ইন্টারভিউতে প্রায়ই এটি O(N) সময়ে (Linear time) করতে বলা হয়!
 * 
 * Optimal Approach (Hash Map + Bucket Sort):
 * ১. প্রথমে একটি ম্যাপ `countMap` দিয়ে প্রতিটি উপাদানের ফ্রিকোয়েন্সি বের করব। (O(N))
 * ২. আমরা একটি "বাকেট" (Bucket) বানাব। এটি হবে একটি ভেক্টর অব ভেক্টর: `vector<vector<int>> buckets(n + 1)`।
 *    - এখানে বাকেটের ইনডেক্স নির্দেশ করবে ফ্রিকোয়েন্সি (Frequency)। 
 *    - আর ওই ইনডেক্সে আমরা সেই উপাদানগুলোকে রাখব যাদের ফ্রিকোয়েন্সি তত।
 *    (যেহেতু কোনো উপাদানের ফ্রিকোয়েন্সি অ্যারের সাইজ `n` এর চেয়ে বেশি হতে পারে না, তাই বাকেটের সাইজ `n + 1`)।
 * ৩. ম্যাপের প্রতিটি উপাদানকে তার ফ্রিকোয়েন্সি ইনডেক্স অনুযায়ী বাকেটে রাখব। (O(N))
 * ৪. শেষে বাকেট অ্যারেটিকে পেছন থেকে (অর্থাৎ সর্বোচ্চ ফ্রিকোয়েন্সি থেকে) ট্রাভার্স করব এবং 
 *    `k` টি উপাদান রেজাল্টে যুক্ত করব। (O(N))
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N) (ম্যাপ এবং বাকেটের জন্য)
 */