#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int max_profit = 0;
        
        for (int i = 1; i < prices.size(); i++) {
            // যদি আজকের দাম গতকালের চেয়ে বেশি হয়, তবে কাল কিনে আজ বিক্রি করলে লাভ হবে
            if (prices[i] > prices[i - 1]) {
                max_profit += (prices[i] - prices[i - 1]);
            }
        }
        
        return max_profit;
    }
};

int main() {
    vector<int> prices = {7, 1, 5, 3, 6, 4};
    
    Solution sol;
    cout << "Max Profit (Multiple Transactions): " << sol.maxProfit(prices) << endl; 
    // Output: 7 (Buy at 1, Sell at 5 -> 4. Buy at 3, Sell at 6 -> 3. Total = 7)
    
    return 0;
}






















/*
 * Problem: 122. Best Time to Buy and Sell Stock II (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনি যতবার খুশি স্টক কেনা-বেচা করতে পারেন (একই দিনে কিনে একই দিনে বিক্রিও করা যায়)।
 * কিন্তু আপনার হাতে একবারে সর্বোচ্চ ১টি স্টক থাকতে পারবে। 
 * 
 * Optimal Approach (Greedy / Valley-Peak):
 * এটি DP দিয়ে করা গেলেও Greedy মেথডে সবচেয়ে সহজে (O(N) time, O(1) space) করা যায়।
 * যেহেতু আমরা যতবার খুশি লেনদেন করতে পারি, তাই যখনই আজকের দাম আগামীকালের চেয়ে কম হবে, 
 * আমরা আজকে কিনে আগামীকাল বিক্রি করে দেব। অর্থাৎ, চার্টে যতগুলো ঊর্ধ্বগামী (upward) ঢাল আছে, 
 * আমরা সবগুলোর প্রফিট যোগ করে নেব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */