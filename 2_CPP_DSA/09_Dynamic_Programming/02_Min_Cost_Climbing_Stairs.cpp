#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n = cost.size();
        
        int prev2 = cost[0];
        int prev1 = cost[1];
        
        for (int i = 2; i < n; i++) {
            // বর্তমান সিঁড়ির খরচ + পেছনের ২টির মধ্যে যেটি ছোট তার খরচ
            int currentCost = cost[i] + min(prev1, prev2);
            
            // উইন্ডো শিফট করা
            prev2 = prev1;
            prev1 = currentCost;
        }
        
        // টপ (n-তম) এ পৌঁছাতে আমাদের (n-1) বা (n-2) থেকে লাফ দিতে হবে। তাই দুটির মধ্যে ন্যূনতমটাই উত্তর।
        return min(prev1, prev2);
    }
};

int main() {
    vector<int> cost = {10, 15, 20};
    
    Solution sol;
    cout << "Min Cost: " << sol.minCostClimbingStairs(cost) << endl; 
    // Output: 15 (Start at 15, jump 2 steps to top)
    
    vector<int> cost2 = {1, 100, 1, 1, 1, 100, 1, 1, 100, 1};
    cout << "Min Cost 2: " << sol.minCostClimbingStairs(cost2) << endl;
    // Output: 6
    
    return 0;
}






















/*
 * Problem: 746. Min Cost Climbing Stairs (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * প্রতিটি সিঁড়িতে একটি খরচ (cost) দেওয়া আছে। আপনি 0-তম বা 1-তম সিঁড়ি থেকে শুরু করতে পারেন।
 * প্রতিবার ১ বা ২ ধাপ ডিঙাতে পারেন। সিঁড়ির একদম উপরে (n-তম পজিশন, যা অ্যারের বাইরে) পৌঁছাতে সর্বনিম্ন কত খরচ হবে?
 * 
 * Optimal Approach (Space Optimized DP):
 * i-তম সিঁড়িতে পৌঁছানোর ন্যূনতম খরচ `dp[i]` নির্ভর করে (i-1) এবং (i-2)-তম সিঁড়িতে পৌঁছানোর খরচের ওপর।
 * সূত্র: `dp[i] = cost[i] + min(dp[i-1], dp[i-2])`
 * 
 * যেহেতু এখানেও আমাদের শুধুমাত্র আগের দুটি মান দরকার, আমরা Space Complexity O(n) থেকে কমিয়ে O(1) করতে পারি।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1) - `cost` অ্যারের মানগুলোই সরাসরি পরিবর্তন করে অথবা দুটি ভ্যারিয়েবল ব্যবহার করে।
 */