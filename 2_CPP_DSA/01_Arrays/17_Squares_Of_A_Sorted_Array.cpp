#include <iostream>
#include <vector>
#include <cmath>

using namespace std;


class Solution {
public:
    vector<int> sortedSquares(vector<int>& nums) {
        int n = nums.size();
        vector<int> result(n); // একই সাইজের আউটপুট অ্যারে
        
        int left = 0;
        int right = n - 1;
        
        // রেজাল্ট অ্যারেটি আমরা পেছন থেকে পূরণ করব
        for (int i = n - 1; i >= 0; i--) {
            int leftSquare = nums[left] * nums[left];
            int rightSquare = nums[right] * nums[right];
            
            // যেটি বড়, সেটি রেজাল্ট অ্যারের শেষে বসবে
            if (leftSquare > rightSquare) {
                result[i] = leftSquare;
                left++; // বাম দিকের কাজ শেষ, তাই এক ঘর ডানে সরছি
            } else {
                result[i] = rightSquare;
                right--; // ডান দিকের কাজ শেষ, তাই এক ঘর বামে সরছি
            }
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {-4, -1, 0, 3, 10};
    
    vector<int> result = sol.sortedSquares(nums);
    
    cout << "Sorted Squares: [";
    for (int i = 0; i < result.size(); i++) {
        cout << result[i] << (i == result.size() - 1 ? "" : ", ");
    }
    cout << "]" << endl; // Output: [0, 1, 9, 16, 100]
    
    return 0;
}
























/*
 * Problem: 977. Squares of a Sorted Array (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি sorted (সাজানো) অ্যারে দেওয়া আছে যেখানে নেগেটিভ সংখ্যাও থাকতে পারে।
 * আমাদের প্রতিটি সংখ্যার বর্গ (square) করে নতুন একটি অ্যারে বানাতে হবে, যেটিও sorted হতে হবে।
 * 
 * Optimal Approach (Two Pointers):
 * যেহেতু অ্যারেতে নেগেটিভ সংখ্যা আছে, তাই নেগেটিভ সংখ্যার বর্গগুলো বড় পজিটিভ সংখ্যা হতে পারে।
 * অ্যারের সবচেয়ে বড় বর্গের মানগুলো হয় একদম শুরুতে (নেগেটিভ সংখ্যা) অথবা একদম শেষে (পজিটিভ সংখ্যা) থাকবে।
 * তাই আমরা দুটি পয়েন্টার ব্যবহার করব (left এবং right)। 
 * আমরা ডান এবং বাম দিকের সংখ্যার বর্গের মধ্যে তুলনা করব। 
 * যেটি বড় হবে, সেটিকে আমরা রেজাল্ট অ্যারের একদম শেষে বসাব এবং সেইদিকের পয়েন্টারকে ভেতরের দিকে সরাব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(n) - রেজাল্ট অ্যারে সংরক্ষণ করার জন্য।
 */