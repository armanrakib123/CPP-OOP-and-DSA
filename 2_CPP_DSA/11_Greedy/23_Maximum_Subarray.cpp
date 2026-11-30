#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int max_sum = nums[0];
        int current_sum = 0;
        
        for (int num : nums) {
            // যদি বর্তমান যোগফল নেগেটিভ হয়ে যায়, তবে তাকে 0 করে নতুন শুরু করা
            if (current_sum < 0) {
                current_sum = 0;
            }
            
            current_sum += num;
            
            max_sum = max(max_sum, current_sum);
        }
        
        return max_sum;
    }
};

int main() {
    vector<int> nums = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    
    Solution sol;
    cout << "Maximum Subarray Sum: " << sol.maxSubArray(nums) << endl; 
    // Output: 6 (Subarray: [4, -1, 2, 1])
    
    return 0;
}






















/*
 * Problem: 53. Maximum Subarray (LeetCode Medium) - **FAANG Most Popular (Kadane's Algo)**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে দেওয়া আছে। এর কন্টিনিউয়াস (consecutive) সাব-অ্যারের সর্বোচ্চ যোগফল বের করতে হবে।
 * 
 * Optimal Approach (Kadane's Algorithm - Greedy/DP):
 * ১. আমরা অ্যারের উপর দিয়ে একবার লুপ চালাব।
 * ২. একটি ভ্যারিয়েবল `current_sum` এ বর্তমান সাব-অ্যারের যোগফল রাখব।
 * ৩. যদি `current_sum` নেগেটিভ (< 0) হয়ে যায়, তবে সেই সাব-অ্যারেটিকে আর সামনে নিয়ে লাভ নেই। 
 *    কারণ নেগেটিভ মান সামনের যেকোনো সংখ্যাকে ছোটই করবে। তাই আমরা `current_sum` কে 0 করে নতুন সাব-অ্যারে শুরু করব (Greedy choice)।
 * ৪. প্রতিটি ধাপে `max_sum = max(max_sum, current_sum)` আপডেট করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */