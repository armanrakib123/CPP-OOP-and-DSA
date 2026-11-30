#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        // maxSum কে প্রথম উপাদানের মান দিয়ে ইনিশিয়ালাইজ করছি (যাতে সব নেগেটিভ সংখ্যা হলেও কাজ করে)
        int maxSum = nums[0]; 
        // currentSum কে 0 দিয়ে ইনিশিয়ালাইজ করছি
        int currentSum = 0; 
        
        // অ্যারের প্রতিটি উপাদানের উপর লুপ চালাচ্ছি
        for (int i = 0; i < nums.size(); i++) {
            // currentSum এর সাথে বর্তমান সংখ্যা যোগ করছি
            currentSum += nums[i]; 
            
            // যদি currentSum আগের maxSum এর চেয়ে বড় হয়, তবে maxSum আপডেট করছি
            if (currentSum > maxSum) {
                maxSum = currentSum;
            }
            
            // যদি currentSum ঋণাত্মক (< 0) হয়ে যায়, তবে এটিকে 0 করে দিচ্ছি
            // কারণ নেগেটিভ যোগফল সামনের সংখ্যাগুলোর সাথে যোগ হলে মোট যোগফল কমিয়ে দেবে
            if (currentSum < 0) {
                currentSum = 0;
            }
        }
        
        // সর্বোচ্চ যোগফল রিটার্ন করছি
        return maxSum;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    
    // ফাংশন কল করছি
    int maxSum = sol.maxSubArray(nums);
    
    // রেজাল্ট প্রিন্ট করছি
    cout << "Maximum Subarray Sum: " << maxSum << endl; // Output: 6 (Subarray: [4, -1, 2, 1])
    
    return 0;
}






















/*
 * Problem: 53. Maximum Subarray (LeetCode Medium)
 * 
 * Approach & Intuition:
 * আমাদের অ্যারের এমন একটি সাব-অ্যারে (নিরবচ্ছিন্ন অংশ) খুঁজে বের করতে হবে যার যোগফল সর্বোচ্চ।
 * 
 * Optimal Approach (Kadane's Algorithm):
 * এই সমস্যার সবচেয়ে জনপ্রিয় সমাধান হলো Kadane's Algorithm.
 * লজিক হলো: আমরা অ্যারের প্রতিটি উপাদান যোগ করতে থাকব। 
 * যদি কোনো সময় যোগফল ঋণাত্মক (negative) হয়ে যায়, তবে সেই অংশটি নিয়ে কোনো লাভ নেই, কারণ তা সামনের যোগফলকে কমিয়ে দেবে। 
 * তাই যোগফল ঋণাত্মক হলে আমরা যোগফলকে 0 করে দেব এবং নতুন করে শুরু করব।
 * এর মধ্যে আমরা সবসময় এ পর্যন্ত পাওয়া সর্বোচ্চ যোগফল (maxSum) ট্র্যাক করব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - কোনো অতিরিক্ত স্পেস নেই।
 */