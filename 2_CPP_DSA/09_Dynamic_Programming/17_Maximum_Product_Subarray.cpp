#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxProduct(vector<int>& nums) {
        if (nums.empty()) return 0;
        
        int maxProductSoFar = nums[0];
        int currMax = nums[0];
        int currMin = nums[0];
        
        for (int i = 1; i < nums.size(); i++) {
            int n = nums[i];
            
            // currMax আপডেট করার সময় পুরোনো currMax দরকার হয়, তাই temp এ রাখছি
            int tempMax = max({n, currMax * n, currMin * n});
            
            // currMin আপডেট
            currMin = min({n, currMax * n, currMin * n});
            
            currMax = tempMax;
            
            // গ্লোবাল ম্যাক্স আপডেট
            maxProductSoFar = max(maxProductSoFar, currMax);
        }
        
        return maxProductSoFar;
    }
};

int main() {
    vector<int> nums = {2, 3, -2, 4};
    
    Solution sol;
    cout << "Max Product Subarray: " << sol.maxProduct(nums) << endl; 
    // Output: 6 (2 * 3)
    
    vector<int> nums2 = {-2, 0, -1};
    cout << "Max Product Subarray 2: " << sol.maxProduct(nums2) << endl; 
    // Output: 0
    
    return 0;
}























/*
 * Problem: 152. Maximum Product Subarray (LeetCode Medium) - **FAANG Sliding DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে দেওয়া আছে (পজিটিভ, নেগেটিভ এবং 0 থাকতে পারে)। 
 * এর কন্টিনিউয়াস (contiguous) সাব-অ্যারের সর্বোচ্চ গুণফল বের করতে হবে।
 * 
 * সমস্যাটি হলো: দুটি নেগেটিভ সংখ্যা গুণ করলে তা হঠাৎ করে বড় পজিটিভ সংখ্যা হয়ে যেতে পারে।
 * আবার, 0 পেলে পুরো গুণফল 0 হয়ে যায়।
 * 
 * Optimal Approach (Two variables tracking Max and Min):
 * আমরা প্রতিটি ধাপে বর্তমান সর্বোচ্চ গুণফল (`currMax`) এবং সর্বনিম্ন গুণফল (`currMin`) ট্র্যাক করব।
 * কারণ যখন একটি নেগেটিভ সংখ্যা আসবে, তখন `currMin` (যা নেগেটিভ ছিল) তার সাথে গুণ হয়ে নতুন `currMax` তৈরি করতে পারে।
 * 
 * ১. যদি সংখ্যাটি নিজেই 0 হয়, তবে Max এবং Min দুটোই 0 হয়ে যাবে, এবং এটি পরের সংখ্যা থেকে নতুন করে সাব-অ্যারে শুরু করার সুযোগ দেবে।
 * ২. প্রতি ধাপে `currMax = max(n, currMax * n, currMin * n)` 
 *    এবং `currMin = min(n, currMax * n, currMin * n)`। (এখানে `currMax` এর আগের মান ব্যবহার করতে হবে)।
 * ৩. `res` এ সবসময় গ্লোবাল ম্যাক্সিমামটি সেভ করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */