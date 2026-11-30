#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxProfit(vector<int>& prices) {
        if (prices.empty()) return 0;
        
        int buy1 = -prices[0];
        int sell1 = 0;
        int buy2 = -prices[0];
        int sell2 = 0;
        
        for (int i = 1; i < prices.size(); i++) {
            // ১ম কেনা: হয় আগের কেনা ধরে রাখব, না হয় আজ কিনব (যেটির খরচ কম)
            buy1 = max(buy1, -prices[i]);
            // ১ম বিক্রি: হয় আগের বিক্রি ধরে রাখব, না হয় আজ বিক্রি করব
            sell1 = max(sell1, buy1 + prices[i]);
            
            // ২য় কেনা: আগের বিক্রি (sell1) থেকে পাওয়া টাকা দিয়ে আজ কিনব
            buy2 = max(buy2, sell1 - prices[i]);
            // ২য় বিক্রি: আজ ২য় বার বিক্রি করব
            sell2 = max(sell2, buy2 + prices[i]);
        }
        
        return sell2;
    }
};

int main() {
    vector<int> prices = {3, 3, 5, 0, 0, 3, 1, 4};
    
    Solution sol;
    cout << "Max Profit (At most 2 transactions): " << sol.maxProfit(prices) << endl; 
    // Output: 6 
    // Buy at 0, sell at 3 (profit 3). Buy at 1, sell at 4 (profit 3). Total = 6.
    
    return 0;
}




















/*
 * Problem: 123. Best Time to Buy and Sell Stock III (LeetCode Hard) - **FAANG State DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনি সর্বোচ্চ ২ বার স্টক কেনা-বেচা (2 Transactions) করতে পারবেন। সর্বোচ্চ প্রফিট কত?
 * 
 * Optimal Approach (State Machine DP O(1) Space):
 * আমাদের ৪টি ভ্যারিয়েবল মেইনটেইন করতে হবে:
 * 1. `buy1`: ১ম বার স্টক কেনার পর আপনার পকেটে সর্বনিম্ন কত টাকা বাকি আছে (নেগেটিভ মানে দেনা)।
 * 2. `sell1`: ১ম বার স্টক বিক্রি করার পর সর্বোচ্চ প্রফিট।
 * 3. `buy2`: ২য় বার স্টক কেনার পর পকেটে সর্বনিম্ন কত টাকা বাকি আছে। 
 *    (এখানে আপনি ১ম বারের প্রফিট `sell1` ব্যবহার করে ২য় স্টক কিনবেন)।
 * 4. `sell2`: ২য় বার স্টক বিক্রি করার পর সর্বোচ্চ প্রফিট।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */