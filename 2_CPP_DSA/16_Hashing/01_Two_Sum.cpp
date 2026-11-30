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
    vector<int> nums = {2, 7, 11, 15};
    int target = 9;
    
    Solution sol;
    vector<int> res = sol.twoSum(nums, target);
    
    cout << "Indices: [" << res[0] << ", " << res[1] << "]" << endl; 
    // Output: [0, 1] (2 + 7 = 9)
    
    return 0;
}


























/*
 * Problem: 1. Two Sum (LeetCode Easy) - **FAANG Most Classic Hash Map**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে `nums` এবং একটি `target` দেওয়া আছে। 
 * অ্যারের দুটি উপাদান বের করতে হবে যাদের যোগফল `target` এর সমান। তাদের ইনডেক্স রিটার্ন করতে হবে।
 * 
 * Optimal Approach (One-pass Hash Map):
 * ১. একটি আনঅর্ডারড ম্যাপ (Hash Map) `numMap` নেব, যা `{number: index}` পেয়ার সেভ করবে।
 * ২. অ্যারের উপর দিয়ে একবার লুপ চালাব।
 * ৩. বর্তমান উপাদানের জন্য আমাদের কী দরকার তা হিসাব করব: `complement = target - nums[i]`।
 * ৪. চেক করব এই `complement` কি আগে থেকেই ম্যাপে আছে কিনা:
 *    - যদি থাকে, তার মানে আমরা দুটি সংখ্যা পেয়ে গেছি! তাদের ইনডেক্স রিটার্ন করে দেব।
 *    - যদি না থাকে, তবে বর্তমান সংখ্যাটি এবং এর ইনডেক্স ম্যাপে সেভ করে রাখব: `numMap[nums[i]] = i`।
 * 
 * Time Complexity: O(N) (লুপ একবার চলে এবং ম্যাপে সার্চ করতে O(1) সময় লাগে)।
 * Space Complexity: O(N) (ম্যাপের জন্য এক্সট্রা স্পেস)।
 */