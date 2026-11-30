#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxProfit(vector<int>& prices) {
        if (prices.empty()) return 0;
        
        int hold = -prices[0]; // স্টক কিনেছি (টাকা কমেছে)
        int sold = 0;          // স্টক বিক্রি করেছি
        int rest = 0;          // কিছুই করিনি
        
        for (int i = 1; i < prices.size(); i++) {
            int nextHold = max(hold, rest - prices[i]);
            int nextSold = hold + prices[i];
            int nextRest = max(rest, sold);
            
            hold = nextHold;
            sold = nextSold;
            rest = nextRest;
        }
        
        // শেষে আমাদের হাতে স্টক রেখে তো লাভ নেই, তাই sold বা rest এর মধ্যে যেটি বড় সেটাই উত্তর।
        return max(sold, rest);
    }
};

int main() {
    vector<int> prices = {1, 2, 3, 0, 2};
    
    Solution sol;
    cout << "Max Profit (Cooldown): " << sol.maxProfit(prices) << endl; 
    // Output: 3 (Buy at 1, Sell at 2 (Profit 1). Cooldown at 3. Buy at 0, Sell at 2 (Profit 2). Total = 3)
    
    return 0;
}






















/*
 * Problem: 309. Best Time to Buy and Sell Stock with Cooldown (LeetCode Medium) - **FAANG State Machine DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * শেয়ার বাজারে আপনি যতবার খুশি স্টক কেনা-বেচা করতে পারেন। তবে একটি শর্ত আছে: 
 * একটি স্টক বিক্রি করার ঠিক পরের দিন আপনি নতুন কোনো স্টক কিনতে পারবেন না (1 day Cooldown)।
 * সর্বোচ্চ কত প্রফিট করা সম্ভব?
 * 
 * Optimal Approach (State Machine DP):
 * প্রতিদিন আপনি ৩টির যেকোনো একটি স্টেটে থাকতে পারেন:
 * ১. `hold` (আপনার হাতে একটি স্টক কেনা আছে)
 * ২. `sold` (আপনি ঠিক আজকে স্টক বিক্রি করেছেন)
 * ৩. `rest` (আপনি কোনো স্টক কেনেননি বা কোয়ালডাউনে আছেন)
 * 
 * স্টেট ট্রানজিশন (State Transitions):
 * - `hold`: আপনি কালকেও hold স্টেটে থাকতে পারেন, অথবা আজকে rest থেকে নতুন স্টক কিনতে পারেন (`rest - price`)।
 * - `sold`: আপনি কাল hold স্টেটে ছিলেন এবং আজকে তা বিক্রি করেছেন (`hold + price`)।
 * - `rest`: আপনি কাল rest এ থাকতে পারেন, অথবা কাল sold স্টেটে ছিলেন এবং আজকে Cooldown এ আছেন (`max(rest, sold)`)।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */