#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;


class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int min_price = INT_MAX; // কেনার জন্য সবচেয়ে কম দাম
        int max_profit = 0;      // সর্বোচ্চ লাভ
        
        for (int i = 0; i < prices.size(); i++) {
            // যদি আজকের দাম আগের সর্বনিম্ন দামের চেয়ে কম হয়, তবে নতুন সর্বনিম্ন দাম সেট করো
            if (prices[i] < min_price) {
                min_price = prices[i];
            } 
            // অন্যথায়, চেক করো আজকে বিক্রি করলে লাভ সর্বোচ্চ হয় কিনা
            else if (prices[i] - min_price > max_profit) {
                max_profit = prices[i] - min_price;
            }
        }
        
        return max_profit;
    }
};

int main() {
    vector<int> prices = {7, 1, 5, 3, 6, 4};
    
    Solution sol;
    cout << "Max Profit: " << sol.maxProfit(prices) << endl; 
    // Output: 5 (Buy at 1, Sell at 6)
    
    return 0;
}























/*
 * Problem: 121. Best Time to Buy and Sell Stock (LeetCode Easy) - **FAANG Most Asked**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * শেয়ার বাজারে কিছু দিনের স্টকের দামের একটি অ্যারে দেওয়া আছে। 
 * আপনি শুধুমাত্র ১ দিন স্টক কিনতে এবং ভবিষ্যতে অন্য কোনো দিন তা বিক্রি করতে পারবেন।
 * সর্বোচ্চ কত প্রফিট করা সম্ভব?
 * 
 * Optimal Approach (Greedy):
 * ১. প্রফিট সর্বোচ্চ করতে হলে, আমাদের সবচেয়ে কম দামে কিনতে হবে এবং সবচেয়ে বেশি দামে বিক্রি করতে হবে।
 * ২. আমরা যখনই অ্যারের উপর দিয়ে লুপ চালাব, তখন এখন পর্যন্ত দেখা সবচেয়ে কম দাম (`min_price`) ট্র্যাক করব।
 * ৩. প্রতিটি দিন আমরা চিন্তা করব: "যদি আমি আজকে স্টকটি বিক্রি করি, তবে আমার লাভ কত হবে?"
 *    আজকের প্রফিট = আজকের দাম - `min_price`।
 * ৪. এই আজকের প্রফিট যদি আগের ম্যাক্সিমাম প্রফিটের চেয়ে বেশি হয়, তবে ম্যাক্সিমাম প্রফিট আপডেট করব।
 * 
 * Time Complexity: O(N) - একবার লুপ চালানো।
 * Space Complexity: O(1)
 */