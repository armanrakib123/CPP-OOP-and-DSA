#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
private:
    // House Robber I এর হেল্পার ফাংশন
    int robLinear(vector<int>& nums, int start, int end) {
        int prev2 = 0;
        int prev1 = 0;
        
        for (int i = start; i <= end; i++) {
            int currentMax = max(nums[i] + prev2, prev1);
            prev2 = prev1;
            prev1 = currentMax;
        }
        return prev1;
    }

public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        if (n == 1) return nums[0]; // একটি মাত্র বাড়ি থাকলে সেটাই উত্তর
        
        // Case 1: 0 to n-2 (প্রথমটি নিলে শেষটি বাদ)
        int max1 = robLinear(nums, 0, n - 2);
        
        // Case 2: 1 to n-1 (প্রথমটি বাদ দিলে শেষটি নেওয়া যাবে)
        int max2 = robLinear(nums, 1, n - 1);
        
        return max(max1, max2);
    }
};

int main() {
    vector<int> nums = {2, 3, 2};
    
    Solution sol;
    cout << "Max Robbed Amount (Circular): " << sol.rob(nums) << endl; 
    // Output: 3 (Rob house 2 (3). Cannot rob 1 and 3 together)
    
    return 0;
}
























/*
 * Problem: 213. House Robber II (LeetCode Medium) - **FAANG Circular DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি House Robber I এর মতোই, তবে এখানে বাড়িগুলো বৃত্তাকারে (circularly) সাজানো।
 * অর্থাৎ, প্রথম বাড়ি এবং শেষ বাড়ি পাশাপাশি অবস্থিত। তাই প্রথম এবং শেষ বাড়িতে একসাথে চুরি করা যাবে না।
 * 
 * Optimal Approach:
 * যেহেতু আমরা প্রথম এবং শেষ বাড়িতে একসাথে চুরি করতে পারব না, আমাদের দুটি আলাদা ক্ষেত্রে (case) হিসাব করতে হবে:
 * Case 1: প্রথম বাড়ি থেকে চুরি শুরু করব, কিন্তু শেষ বাড়িটি বাদ দেব (Index 0 থেকে N-2)।
 * Case 2: দ্বিতীয় বাড়ি থেকে চুরি শুরু করব, এবং শেষ বাড়ি পর্যন্ত যাব (Index 1 থেকে N-1)।
 * 
 * এরপর এই দুটি কেস থেকে প্রাপ্ত সর্বোচ্চ টাকার পরিমাণ (Max) হবে আমাদের উত্তর।
 * 
 * Time Complexity: O(n) - দুটি আলাদা লুপ হলেও লিনিয়ার টাইম।
 * Space Complexity: O(1)
 */