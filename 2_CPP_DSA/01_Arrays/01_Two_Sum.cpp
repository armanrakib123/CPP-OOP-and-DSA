#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> numMap; 
        
        for (int i = 0; i < nums.size(); i++) {
            int complement = target - nums[i]; 
            
            if (numMap.find(complement) != numMap.end()) {
                return {numMap[complement], i}; 
            }
            numMap[nums[i]] = i; 
        }
        return {}; 
    }
};

int main() {
    Solution sol;
    vector<int> nums = {2, 7, 11, 15};
    int target = 26;
    
    vector<int> result = sol.twoSum(nums, target);
    
    if(result.size() == 2)
        cout << "Indices: [" << result[0] << ", " << result[1] << "]" << endl;  // Output: [2, 3]
    
    return 0;
}
























/*
 * Problem: 1. Two Sum (LeetCode Easy)
 * 
 * Approach & Intuition:
 * আমাদের কাছে একটি array (nums) এবং একটি target value দেওয়া আছে। আমাদের এমন দুটি সংখ্যার ইনডেক্স বের করতে হবে যাদের যোগফল target এর সমান।
 * Brute force (O(n^2)) এ দুটি লুপ ব্যবহার করে করা যায়। কিন্তু Optimal Approach (O(n)) এর জন্য আমরা Hash Map (unordered_map) ব্যবহার করব।
 * Hash Map এ আমরা প্রতিটি সংখ্যা এবং তার ইনডেক্স সেভ করে রাখব। 
 * প্রতিটি সংখ্যার জন্য আমরা দেখব যে (target - বর্তমান সংখ্যা) Hash Map এ আছে কি না। 
 * যদি থাকে, তার মানে আমরা দুটি সংখ্যা পেয়ে গেছি!
 * 
 * Time Complexity: O(n) - কারণ আমরা অ্যারেটি একবারই ট্রাভার্স করছি।
 * Space Complexity: O(n) - Hash Map এর জন্য।
 */