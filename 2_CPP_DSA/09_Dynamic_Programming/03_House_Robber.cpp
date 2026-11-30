#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        
        int prev2 = 0; // i-2
        int prev1 = nums[0]; // i-1
        
        for (int i = 1; i < n; i++) {
            // চুরি করলে: বর্তমান বাড়ির টাকা + (i-2) এর টাকা
            int robCurrent = nums[i] + prev2;
            
            // চুরি না করলে: (i-1) এর টাকা
            int skipCurrent = prev1;
            
            // দুটির মধ্যে যেটি বড়
            int currentMax = max(robCurrent, skipCurrent);
            
            // শিফট
            prev2 = prev1;
            prev1 = currentMax;
        }
        
        return prev1;
    }
};

int main() {
    vector<int> nums = {2, 7, 9, 3, 1};
    
    Solution sol;
    cout << "Max Robbed Amount: " << sol.rob(nums) << endl; 
    // Output: 12 (Rob house 1 (2), house 3 (9), house 5 (1) = 2 + 9 + 1 = 12)
    
    return 0;
}























/*
 * Problem: 198. House Robber (LeetCode Medium) - **FAANG Classic DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একজন চোর একটি রাস্তার সারিবদ্ধ বাড়িতে চুরি করতে চায়। কিন্তু পর পর দুটি বাড়িতে চুরি করলে অ্যালার্ম বেজে যাবে।
 * প্রতিটি বাড়িতে কিছু টাকা (nums[i]) আছে। অ্যালার্ম না বাজিয়ে চোর সর্বোচ্চ কত টাকা চুরি করতে পারে?
 * 
 * Optimal Approach (Space Optimized DP):
 * i-তম বাড়ির ক্ষেত্রে চোরের কাছে দুটি অপশন আছে:
 * ১. i-তম বাড়িতে চুরি করবে: তাহলে সে (i-1)-তম বাড়িতে চুরি করতে পারবে না। মোট টাকা = `nums[i] + dp[i-2]`
 * ২. i-তম বাড়িতে চুরি করবে না: তাহলে সে (i-1)-তম বাড়ি থেকে পাওয়া সর্বোচ্চ টাকাই রেখে দেবে। মোট টাকা = `dp[i-1]`
 * 
 * সূত্র: `dp[i] = max(nums[i] + dp[i-2], dp[i-1])`
 * 
 * যেহেতু এখানেও মাত্র আগের দুটি স্টেট (prev1 এবং prev2) দরকার, আমরা O(1) স্পেস ব্যবহার করব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */