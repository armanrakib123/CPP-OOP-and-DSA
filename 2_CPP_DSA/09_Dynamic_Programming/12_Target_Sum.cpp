#include <iostream>
#include <vector>
#include <numeric>

using namespace std;


class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        
        // Edge cases
        if (sum < abs(target) || (sum + target) % 2 != 0) {
            return 0;
        }
        
        int P = (sum + target) / 2; // আমাদের নতুন টার্গেট সাবসেট সাম
        
        vector<int> dp(P + 1, 0);
        dp[0] = 1; // 0 যোগফল তৈরির উপায় ১টি (কিছু না নিয়ে)
        
        for (int num : nums) {
            for (int i = P; i >= num; i--) {
                dp[i] += dp[i - num];
            }
        }
        
        return dp[P];
    }
};

int main() {
    vector<int> nums = {1, 1, 1, 1, 1};
    int target = 3;
    
    Solution sol;
    cout << "Total Target Sum Ways: " << sol.findTargetSumWays(nums, target) << endl; 
    // Output: 5 (-1+1+1+1+1 = 3, etc.)
    
    return 0;
}





















/*
 * Problem: 494. Target Sum (LeetCode Medium) - **FAANG 0/1 Knapsack Variation**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে এবং একটি `target` দেওয়া আছে। আপনি অ্যারের প্রতিটি নাম্বারের আগে '+' বা '-' চিহ্ন বসাতে পারেন।
 * এমন কতগুলো ভিন্ন উপায়ে চিহ্ন বসানো যায় যেন যোগফল `target` এর সমান হয়?
 * 
 * Mathematical Approach:
 * ধরি, যেসব নাম্বারের আগে '+' বসাব তাদের যোগফল = P (Positive subset)
 * যেসব নাম্বারের আগে '-' বসাব তাদের যোগফল = N (Negative subset)
 * 
 * আমরা জানি: P - N = target  ---- (১)
 * আবার:      P + N = Total_Sum ---- (২)
 * (১) ও (২) যোগ করলে পাই:
 * 2P = Total_Sum + target 
 * => P = (Total_Sum + target) / 2
 * 
 * এখন আমাদের সমস্যাটি হলো: "অ্যারে থেকে কিছু উপাদান নিয়ে P যোগফল তৈরির মোট কতগুলো উপায় (Combinations) আছে?"
 * এটি হুবহু Coin Change II (0/1 Knapsack Variation) এর মতো।
 * 
 * Optimal Approach (1D DP):
 * ১. `Total_Sum + target` যদি বিজোড় হয়, বা `Total_Sum < abs(target)` হয়, তবে 0 রিটার্ন করব।
 * ২. একটি 1D `dp` অ্যারে নেব। `dp[0] = 1`।
 * ৩. প্রতিটি নাম্বারের জন্য পেছনের দিক থেকে (Reverse) লুপ চালিয়ে `dp` আপডেট করব।
 * 
 * Time Complexity: O(N * Target)
 * Space Complexity: O(Target)
 */