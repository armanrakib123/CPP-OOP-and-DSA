#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxProduct(vector<int>& nums) {
        if (nums.empty()) return 0;
        
        // শুরুতে max_prod এবং min_prod উভয়কেই প্রথম উপাদান দিয়ে সেট করছি
        int max_prod = nums[0];
        int min_prod = nums[0];
        // সামগ্রিক সর্বোচ্চ গুণফল
        int result = nums[0];
        
        for (int i = 1; i < nums.size(); i++) {
            // যদি বর্তমান সংখ্যাটি নেগেটিভ হয়, তবে max_prod এবং min_prod অদলবদল করে দিচ্ছি
            if (nums[i] < 0) {
                swap(max_prod, min_prod);
            }
            
            // বর্তমান সংখ্যাটি নিয়ে নতুন max_prod হিসাব করছি
            max_prod = max(nums[i], max_prod * nums[i]);
            // বর্তমান সংখ্যাটি নিয়ে নতুন min_prod হিসাব করছি
            min_prod = min(nums[i], min_prod * nums[i]);
            
            // রেজাল্ট আপডেট করছি
            result = max(result, max_prod);
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {2, 3, -2, 4};
    
    int result = sol.maxProduct(nums);
    cout << "Maximum Product Subarray: " << result << endl; // Output: 6 (Subarray: [2, 3])
    
    return 0;
}























/*
 * Problem: 152. Maximum Product Subarray (LeetCode Medium)
 * 
 * Approach & Intuition:
 * আমাদের এমন একটি সাব-অ্যারে খুঁজে বের করতে হবে যার উপাদানগুলোর গুণফল সর্বোচ্চ।
 * এটা Kadane's Algorithm এর মতো, কিন্তু এখানে নেগেটিভ (negative) সংখ্যার কারণে সমস্যা হতে পারে।
 * কারণ দুটি নেগেটিভ সংখ্যার গুণফল একটি বড় পজিটিভ সংখ্যা হতে পারে। 
 * তাই শুধু সর্বোচ্চ গুণফল (maxProduct) রাখলেই হবে না, সর্বনিম্ন গুণফলও (minProduct) মনে রাখতে হবে।
 * 
 * যখন আমরা একটি নেগেটিভ সংখ্যা পাই, তখন সর্বোচ্চ এবং সর্বনিম্ন গুণফল অদলবদল (swap) হয়ে যায় (কারণ নেগেটিভ * নেগেটিভ = পজিটিভ)।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - কোনো অতিরিক্ত স্পেস নেই।
 */