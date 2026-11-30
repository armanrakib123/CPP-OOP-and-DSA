#include <iostream>
#include <vector>
#include <numeric>

using namespace std;


class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        
        // যোগফল বিজোড় হলে দুইভাগ করা সম্ভব নয়
        if (sum % 2 != 0) return false;
        
        int target = sum / 2;
        vector<bool> dp(target + 1, false);
        dp[0] = true; // 0 যোগফল সবসময়ই সম্ভব (কিছু না নিয়ে)
        
        for (int num : nums) {
            // পেছনের দিক থেকে (Reverse) লুপ চালাব
            for (int i = target; i >= num; i--) {
                // i যোগফল সম্ভব যদি (i - num) আগে থেকেই সম্ভব হয়ে থাকে
                dp[i] = dp[i] || dp[i - num];
            }
        }
        
        return dp[target];
    }
};

int main() {
    vector<int> nums = {1, 5, 11, 5};
    
    Solution sol;
    cout << "Can Partition Equal Subset Sum? " << (sol.canPartition(nums) ? "Yes" : "No") << endl; 
    // Output: Yes (Subset 1: {1, 5, 5} = 11, Subset 2: {11} = 11)
    
    return 0;
}






















/*
 * Problem: 416. Partition Equal Subset Sum (LeetCode Medium) - **FAANG 0/1 Knapsack**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি পজিটিভ ইন্টিজারের অ্যারে দেওয়া আছে। আমাদের বলতে হবে, অ্যারেটিকে দুটি সমান সাবসেটে ভাগ করা সম্ভব কিনা 
 * যাদের যোগফল (sum) সমান হবে।
 * 
 * Optimal Approach (1D DP - 0/1 Knapsack):
 * ১. প্রথমে অ্যারের সব উপাদানের মোট যোগফল (Total Sum) বের করব।
 * ২. যদি মোট যোগফল বিজোড় (odd) হয়, তবে তাকে দুই ভাগে ভাগ করা অসম্ভব (False)।
 * ৩. যদি জোড় (even) হয়, তবে আমাদের টার্গেট হবে `target = Total Sum / 2`।
 *    এখন সমস্যাটি 0/1 Knapsack এর মত হয়ে গেল: "অ্যারে থেকে কিছু উপাদান নিয়ে কি `target` যোগফল তৈরি করা সম্ভব?"
 * ৪. একটি 1D `dp` অ্যারে নেব, যেখানে `dp[i]` মানে `i` যোগফল তৈরি করা সম্ভব কিনা। `dp[0] = true`।
 * ৫. প্রতিটি নাম্বারের জন্য আমরা টার্গেট থেকে শুরু করে পেছনের দিকে (Reverse Order) লুপ চালাব।
 *    (পেছনের দিকে চালানোর কারণ হলো, একই নাম্বার যেন একাধিকবার ব্যবহার না হয় - 0/1 Knapsack রুল)।
 * 
 * Time Complexity: O(N * (Sum/2))
 * Space Complexity: O(Sum/2) - 1D DP Array.
 */