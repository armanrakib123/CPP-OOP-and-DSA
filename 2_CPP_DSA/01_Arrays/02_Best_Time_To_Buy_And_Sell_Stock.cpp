#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // যদি কোনো দাম না থাকে, তবে লাভ 0
        if (prices.empty()) return 0;
        
        // প্রথম দিনের দামকে প্রাথমিকভাবে সর্বনিম্ন দাম হিসেবে ধরে নিচ্ছি
        int minPrice = prices[0]; 
        // প্রাথমিকভাবে সর্বোচ্চ লাভ 0
        int maxProfit = 0; 
        
        // দ্বিতীয় দিন (index 1) থেকে শুরু করে শেষ পর্যন্ত লুপ চালাচ্ছি
        for (int i = 1; i < prices.size(); i++) {
            // যদি আজকের দাম আগের সর্বনিম্ন দামের চেয়েও কম হয়, তবে minPrice আপডেট করছি
            if (prices[i] < minPrice) {
                minPrice = prices[i];
            } 
            // তা না হলে, আজকের দামে বিক্রি করলে লাভ কত হবে তা হিসাব করছি
            else {
                // বর্তমান লাভ (আজকের দাম - কেনার সর্বনিম্ন দাম)
                int currentProfit = prices[i] - minPrice;
                // যদি বর্তমান লাভ আগের সর্বোচ্চ লাভের চেয়ে বেশি হয়, তবে তা আপডেট করছি
                maxProfit = max(maxProfit, currentProfit);
            }
        }
        
        // অবশেষে সর্বোচ্চ লাভ রিটার্ন করছি
        return maxProfit; 
    }
};

int main() {
    Solution sol;
    vector<int> prices = {7, 1, 5, 3, 6, 4};
    
    // ফাংশন কল করছি
    int profit = sol.maxProfit(prices);
    
    // রেজাল্ট প্রিন্ট করছি
    cout << "Maximum Profit: " << profit << endl; // Output: 5 (Buy at 1, Sell at 6)
    
    return 0;
}





















/*
 * Problem: 121. Best Time to Buy and Sell Stock (LeetCode Easy)
 * 
 * Approach & Intuition:
 * আমাদের কাছে একটি অ্যারে আছে যেখানে প্রতিটি উপাদান একটি নির্দিষ্ট দিনের স্টকের দাম নির্দেশ করে।
 * আমাদের সর্বোচ্চ লাভ (maximum profit) বের করতে হবে। আমরা কেবল একবার কিনতে এবং একবার বিক্রি করতে পারব।
 * 
 * Optimal Approach: আমরা বাম থেকে ডান দিকে অ্যারেটি ট্রাভার্স করব। 
 * এর মধ্যে আমরা এ পর্যন্ত পাওয়া সর্বনিম্ন দাম (minPrice) মনে রাখব। 
 * এবং প্রতিটি দিনে যদি বিক্রি করি, তবে লাভ কত হবে (বর্তমান দাম - minPrice) তা হিসাব করব। 
 * তারপর সর্বোচ্চ লাভ (maxProfit) আপডেট করব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - কোনো অতিরিক্ত স্পেস ব্যবহার করিনি।
 */