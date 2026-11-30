#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();
        if (n == 0 || k == 0) return 0;
        
        // যদি k অনেক বড় হয়, তবে আমরা যতবার খুশি ট্রেড করতে পারি (Greedy)
        if (k >= n / 2) {
            int profit = 0;
            for (int i = 1; i < n; i++) {
                if (prices[i] > prices[i - 1]) {
                    profit += (prices[i] - prices[i - 1]);
                }
            }
            return profit;
        }
        
        // DP Arrays for k transactions
        vector<int> buy(k + 1, -1000000); // Initialized to very small
        vector<int> sell(k + 1, 0);
        
        for (int p : prices) {
            for (int j = 1; j <= k; j++) {
                // j-তম কেনার ক্ষেত্রে: হয় আগে কিনেছিলাম, না হয় (j-1)-তম বিক্রির টাকা দিয়ে আজ কিনব
                buy[j] = max(buy[j], sell[j - 1] - p);
                
                // j-তম বিক্রির ক্ষেত্রে: হয় আগে বিক্রি করেছিলাম, না হয় আজ বিক্রি করব
                sell[j] = max(sell[j], buy[j] + p);
            }
        }
        
        return sell[k];
    }
};

int main() {
    vector<int> prices = {3, 2, 6, 5, 0, 3};
    int k = 2;
    
    Solution sol;
    cout << "Max Profit (At most " << k << " transactions): " << sol.maxProfit(k, prices) << endl; 
    // Output: 7 (Buy 2 sell 6 -> 4. Buy 0 sell 3 -> 3. Total 7)
    
    return 0;
}



















/*
 * Problem: 188. Best Time to Buy and Sell Stock IV (LeetCode Hard) - **FAANG K Transactions**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এবার আপনি সর্বোচ্চ `k` বার স্টক কেনা-বেচা (k Transactions) করতে পারবেন।
 * এটি Stock III (k=2) এর একটি জেনারালাইজড ভার্সন।
 * 
 * Optimal Approach (1D DP Array for States):
 * ১. যদি `k >= N/2` হয়, তবে এটি মূলত "Best Time to Buy and Sell Stock II" (যতবার খুশি কেনা বেচা) হয়ে যায়।
 * ২. অন্যথায়, আমরা `buy` এবং `sell` এর জন্য `k` সাইজের দুটি অ্যারে নেব।
 * ৩. `buy[j]` হবে `j`-তম ট্রানজেকশনে স্টক কেনার পর পকেটে থাকা সর্বোচ্চ টাকা।
 * ৪. `sell[j]` হবে `j`-তম ট্রানজেকশনে স্টক বিক্রি করার পর সর্বোচ্চ প্রফিট।
 * 
 * Time Complexity: O(N * K)
 * Space Complexity: O(K)
 */