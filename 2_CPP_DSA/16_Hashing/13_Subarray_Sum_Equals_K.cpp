#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;


class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> prefixMap;
        
        // শুরুতে 0 যোগফল একবার আছে ধরে নেব
        prefixMap[0] = 1;
        
        int current_sum = 0;
        int count = 0;
        
        for (int i = 0; i < nums.size(); i++) {
            current_sum += nums[i];
            
            int remove_sum = current_sum - k;
            
            // যদি (current_sum - k) আগে থেকে থাকে, তার মানে আমরা k যোগফলের সাব-অ্যারে পেয়েছি
            if (prefixMap.find(remove_sum) != prefixMap.end()) {
                count += prefixMap[remove_sum];
            }
            
            // বর্তমান যোগফলটিকে ম্যাপে যোগ করো
            prefixMap[current_sum]++;
        }
        
        return count;
    }
};

int main() {
    vector<int> nums = {1, 1, 1};
    int k = 2;
    
    Solution sol;
    cout << "Total subarrays with sum " << k << ": " << sol.subarraySum(nums, k) << endl; 
    // Output: 2 ([1,1] and [1,1])
    
    return 0;
}
























/*
 * Problem: 560. Subarray Sum Equals K (LeetCode Medium) - **FAANG Prefix Sum + Hash Map Masterpiece**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে এবং একটি `k` দেওয়া আছে। 
 * আপনাকে বের করতে হবে কতগুলো কন্টিনিউয়াস (continuous) সাব-অ্যারের যোগফল `k` এর সমান।
 * (সাব-অ্যারেতে নেগেটিভ সংখ্যাও থাকতে পারে, তাই স্লাইডিং উইন্ডো কাজ করবে না)।
 * 
 * Optimal Approach (Prefix Sum with Hash Map):
 * ১. আমরা যদি যেকোনো ইনডেক্স `i` পর্যন্ত মোট যোগফল (Prefix Sum) জানি, 
 *    তবে `j` থেকে `i` পর্যন্ত সাব-অ্যারের যোগফল হবে: `prefix[i] - prefix[j-1]`।
 * ২. আমাদের দরকার `prefix[i] - prefix[j-1] == k`।
 *    এটি সমাধান করলে পাই: `prefix[j-1] = prefix[i] - k`।
 * ৩. এর মানে হলো: বর্তমান ইনডেক্সে আসার আগে আমরা কতবার `current_sum - k` যোগফলটি দেখেছি? 
 *    যতবার দেখেছি, ততগুলো সাব-অ্যারে তৈরি করা সম্ভব যার যোগফল `k`!
 * ৪. আমরা একটি Hash Map `prefixMap` রাখব যা সেভ করবে: `{prefix_sum : count}`।
 * ৫. লুপ চালানোর আগে `prefixMap[0] = 1` সেট করে নেব। (কারণ যোগফল ঠিক `k` হলে `current_sum - k = 0` হবে)।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */