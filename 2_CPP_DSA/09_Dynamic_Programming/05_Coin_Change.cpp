#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        // (amount + 1) কে Infinity হিসেবে ধরা হয়েছে
        vector<int> dp(amount + 1, amount + 1);
        
        // Base case: 0 বানাতে 0 টি কয়েন লাগে
        dp[0] = 0;
        
        for (int i = 1; i <= amount; i++) {
            for (int coin : coins) {
                // কয়েনটি যদি বর্তমান এমাউন্টের (i) সমান বা ছোট হয়
                if (i - coin >= 0) {
                    // ১টি কয়েন ব্যবহার করলাম + বাকি এমাউন্টের (i - coin) জন্য কয়টি কয়েন লাগে
                    dp[i] = min(dp[i], 1 + dp[i - coin]);
                }
            }
        }
        
        // যদি Infinity থেকে যায়, মানে সম্ভব না
        return dp[amount] > amount ? -1 : dp[amount];
    }
};

int main() {
    vector<int> coins = {1, 2, 5};
    int amount = 11;
    
    Solution sol;
    cout << "Min Coins Needed: " << sol.coinChange(coins, amount) << endl; 
    // Output: 3 (5 + 5 + 1)
    
    return 0;
}























/*
 * Problem: 322. Coin Change (LeetCode Medium) - **FAANG Classic Knapsack Variation**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে কিছু কয়েনের মান (coins array) এবং একটি টার্গেট এমাউন্ট (amount) আছে।
 * আপনাকে ওই এমাউন্ট তৈরি করতে হবে সর্বনিম্ন (minimum) কতগুলো কয়েন ব্যবহার করে। 
 * প্রতিটি কয়েন অসীম সংখ্যক (infinite supply) বার ব্যবহার করা যাবে।
 * 
 * Optimal Approach (1D DP - Bottom-Up):
 * এটি একটি Unbounded Knapsack প্রবলেম।
 * `dp[i]` = `i` এমাউন্ট তৈরি করতে সর্বনিম্ন কয়েন সংখ্যা।
 * ১. প্রথমে `dp` অ্যারে তৈরি করব যার সাইজ `amount + 1` এবং এর প্রাথমিক মান হবে `amount + 1` (যেহেতু এটি Infinity হিসেবে কাজ করবে, বড় কোনো মান)। 
 *    `dp[0] = 0` কারণ ০ এমাউন্টের জন্য ০ টি কয়েন লাগে।
 * ২. এরপর 1 থেকে `amount` পর্যন্ত প্রতিটি মানের জন্য (i) চেক করব:
 *    যদি বর্তমান কয়েনটি i এর চেয়ে ছোট বা সমান হয়, তবে `dp[i] = min(dp[i], 1 + dp[i - coin])`
 * ৩. সবশেষে যদি `dp[amount]` পরিবর্তন না হয় (Infinity থাকে), তার মানে এমাউন্টটি তৈরি করা সম্ভব নয় (-1)।
 * 
 * Time Complexity: O(amount * N) - যেখানে N হলো কয়েনের সংখ্যা।
 * Space Complexity: O(amount) - 1D DP Array।
 */