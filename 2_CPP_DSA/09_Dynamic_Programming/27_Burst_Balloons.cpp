#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        
        // দুই পাশে 1 অ্যাড করা
        vector<int> b(n + 2, 1);
        for (int i = 0; i < n; i++) {
            b[i + 1] = nums[i];
        }
        
        // 2D DP Table
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));
        
        // len হলো রেঞ্জের সাইজ
        for (int len = 1; len <= n; len++) {
            for (int i = 1; i <= n - len + 1; i++) {
                int j = i + len - 1;
                
                // k হলো সেই বেলুন যা এই রেঞ্জে সবার শেষে ফাটবে
                for (int k = i; k <= j; k++) {
                    int coins = dp[i][k - 1] + dp[k + 1][j] + (b[i - 1] * b[k] * b[j + 1]);
                    dp[i][j] = max(dp[i][j], coins);
                }
            }
        }
        
        return dp[1][n]; // 1 থেকে n পর্যন্ত রেঞ্জের সর্বোচ্চ কয়েন
    }
};

int main() {
    vector<int> nums = {3, 1, 5, 8};
    
    Solution sol;
    cout << "Max Coins from Bursting Balloons: " << sol.maxCoins(nums) << endl; 
    // Output: 167 
    // 1st: 1 -> 3*1*5=15
    // 2nd: 5 -> 3*5*8=120
    // 3rd: 3 -> 1*3*8=24
    // 4th: 8 -> 1*8*1=8
    // Total = 15+120+24+8 = 167
    
    return 0;
}




























/*
 * Problem: 312. Burst Balloons (LeetCode Hard) - **FAANG Matrix Chain Multiplication Pattern**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু বেলুন দেওয়া আছে। `i`-তম বেলুন ফাটানোর (burst) পর আপনি কয়েন পাবেন: `nums[i-1] * nums[i] * nums[i+1]`।
 * ফাটার পর ওই বেলুনটি ভ্যানিশ হয়ে যায় এবং পাশের বেলুনগুলো একসাথে হয়ে যায়।
 * বাউন্ডারির বাইরে বেলুন থাকলে তার মান 1 ধরতে হবে। সর্বোচ্চ কত কয়েন পাওয়া সম্ভব?
 * 
 * Optimal Approach (Interval DP - Bottom Up):
 * যদি আমরা প্রথম কোন বেলুনটি ফাটাব তা চিন্তা করি, তবে সমস্যাটি কঠিন হয়ে যায় (কারণ সাব-প্রবলেমগুলো নির্ভরশীল হয়ে যায়)।
 * এর বদলে আমরা উল্টো চিন্তা করব: "সবার শেষে (last)" কোন বেলুনটি ফাটাব?
 * 
 * ১. প্রথমে `nums` এর দুই পাশে 1 যোগ করে নেব (Boundary handling)।
 * ২. একটি 2D `dp[i][j]` নেব, যা `(i, j)` রেঞ্জের (এক্সক্লুসিভ বাদে) বেলুনগুলো ফাটিয়ে সর্বোচ্চ কত কয়েন পাওয়া যায় তা স্টোর করবে।
 * ৩. আমরা লুপ চালাব লেন্থ `len` (1 থেকে n) ধরে।
 * ৪. রেঞ্জের প্রতিটি বেলুন `k` এর জন্য চেক করব: "যদি `k`-তম বেলুনটি এই রেঞ্জের সবার শেষে ফাটে, তবে প্রফিট কত?"
 *    প্রফিট = `dp[i][k-1] + dp[k+1][j] + (nums[i-1] * nums[k] * nums[j+1])`
 * ৫. সব `k` এর মধ্যে সর্বোচ্চ মানটি `dp[i][j]` এ রাখব।
 * 
 * Time Complexity: O(N^3)
 * Space Complexity: O(N^2)
 */