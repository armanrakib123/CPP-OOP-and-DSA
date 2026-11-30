#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int change(int amount, vector<int>& coins) {
        vector<int> dp(amount + 1, 0);
        
        // Base case: 0 এমাউন্ট তৈরির উপায় ১টি
        dp[0] = 1;
        
        // ১. কয়েনের লুপ আগে (Combinations এর জন্য)
        for (int coin : coins) {
            // ২. এমাউন্টের লুপ পরে
            for (int i = coin; i <= amount; i++) {
                // বর্তমান এমাউন্ট তৈরির উপায় = আগের উপায় + বাকি এমাউন্ট (i - coin) তৈরির উপায়
                dp[i] += dp[i - coin];
            }
        }
        
        return dp[amount];
    }
};

int main() {
    vector<int> coins = {1, 2, 5};
    int amount = 5;
    
    Solution sol;
    cout << "Total Ways to Make Amount: " << sol.change(amount, coins) << endl; 
    // Output: 4 
    // Ways: (5), (2+2+1), (2+1+1+1), (1+1+1+1+1)
    
    return 0;
}































/*
 * Problem: 518. Coin Change II (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Coin Change I এ আমাদের "ন্যূনতম কয়েন" বের করতে হতো। 
 * আর Coin Change II তে বের করতে হবে "মোট কতগুলো ভিন্ন উপায়ে" (Number of Combinations) এমাউন্টটি তৈরি করা যায়।
 * 
 * Optimal Approach (1D DP - Unbounded Knapsack):
 * `dp[i]` = `i` এমাউন্ট তৈরি করার মোট উপায়।
 * ১. `dp[0] = 1` কারণ ০ এমাউন্ট তৈরি করার ঠিক ১টি উপায় আছে (কোনো কয়েন না নেওয়া)।
 * ২. এখানে লুপের অর্ডারিং খুবই গুরুত্বপূর্ণ! আমরা প্রথমে "কয়েন" এর লুপ চালাব, তারপর "এমাউন্ট" এর। 
 *    এর ফলে আমরা Combinations পাব (যেমন 2+3 এবং 3+2 একই ধরা হবে)।
 *    যদি আমরা উল্টো (প্রথমে এমাউন্ট, তারপর কয়েন) চালাতাম, তবে Permutations পেতাম, যা এই সমস্যার জন্য ভুল।
 * ৩. সূত্র: `dp[i] = dp[i] + dp[i - coin]`
 * 
 * Time Complexity: O(amount * N)
 * Space Complexity: O(amount)
 */