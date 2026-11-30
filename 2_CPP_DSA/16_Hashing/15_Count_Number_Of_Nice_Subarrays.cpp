#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;


class Solution {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        unordered_map<int, int> countMap;
        
        // শুরুতে 0 বিজোড় সংখ্যা একবার আছে
        countMap[0] = 1;
        
        int current_odd_count = 0;
        int total_subarrays = 0;
        
        for (int num : nums) {
            // যদি বিজোড় হয়, তবে কাউন্ট ১ বাড়াও
            if (num % 2 != 0) {
                current_odd_count++;
            }
            
            int needed_count = current_odd_count - k;
            
            // যদি (current - k) আগে থেকে থাকে
            if (countMap.find(needed_count) != countMap.end()) {
                total_subarrays += countMap[needed_count];
            }
            
            // বর্তমান কাউন্ট ম্যাপে যোগ করো
            countMap[current_odd_count]++;
        }
        
        return total_subarrays;
    }
};

int main() {
    vector<int> nums = {1, 1, 2, 1, 1};
    int k = 3;
    
    Solution sol;
    cout << "Number of Nice Subarrays: " << sol.numberOfSubarrays(nums, k) << endl; 
    // Output: 2 ([1,1,2,1] and [1,2,1,1])
    
    return 0;
}



























/*
 * Problem: 1248. Count Number of Nice Subarrays (LeetCode Medium) - **FAANG Subarray Sum Variation**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে `nums` এবং একটি `k` দেওয়া আছে। 
 * আপনাকে এমন "Nice Subarrays" এর সংখ্যা বের করতে হবে, যেগুলোতে ঠিক `k` টি বিজোড় (odd) সংখ্যা আছে।
 * 
 * Optimal Approach (Prefix Sum/Count with Hash Map):
 * এটি হুবহু "Subarray Sum Equals K" (Problem 560) এর মতো!
 * পার্থক্য শুধু এখানে আমরা সংখ্যাগুলোর যোগফল বের না করে, "বিজোড় সংখ্যার কাউন্ট" (odd count) বের করব।
 * 
 * ১. যদি সংখ্যাটি বিজোড় হয়, তবে `current_odd_count++`।
 * ২. একটি ম্যাপ `countMap` এ রাখব `{current_odd_count : frequency}`।
 * ৩. আমরা খুঁজব: এর আগে আমরা কতবার `current_odd_count - k` দেখেছি? 
 *    ততগুলো সাব-অ্যারে আছে যেখানে ঠিক `k` টি বিজোড় সংখ্যা আছে।
 * ৪. শুরুতে `countMap[0] = 1` রাখব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 * 
 * (বিঃদ্রঃ এটি Three Pointers / Sliding Window দিয়েও O(1) স্পেসে সলভ করা যায়, 
 * কিন্তু Hash Map এর অ্যাপ্রোচটি Subarray Sum Equals K এর সাথে মিল থাকায় মনে রাখা সহজ)।
 */