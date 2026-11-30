#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int nonZeroIndex = 0; // এটি ট্র্যাক করবে পরবর্তী non-zero সংখ্যা কোথায় বসবে
        
        // অ্যারে ট্রাভার্স করছি
        for (int i = 0; i < nums.size(); i++) {
            // যদি সংখ্যাটি 0 না হয়
            if (nums[i] != 0) {
                // সংখ্যাটিকে nonZeroIndex পজিশনে নিয়ে আসছি
                nums[nonZeroIndex] = nums[i];
                nonZeroIndex++; // nonZeroIndex এক ঘর সামনে এগিয়ে দিচ্ছি
            }
        }
        
        // বাকি থাকা পজিশনগুলোতে 0 বসিয়ে দিচ্ছি
        for (int i = nonZeroIndex; i < nums.size(); i++) {
            nums[i] = 0;
        }
    }
};

int main() {
    Solution sol;
    vector<int> nums = {0, 1, 0, 3, 12};
    
    sol.moveZeroes(nums);
    
    cout << "Array after moving zeroes: [";
    for (int i = 0; i < nums.size(); i++) {
        cout << nums[i] << (i == nums.size() - 1 ? "" : ", ");
    }
    cout << "]" << endl; // Output: [1, 3, 12, 0, 0]
    
    return 0;
}
























/*
 * Problem: 283. Move Zeroes (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি অ্যারে দেওয়া আছে। সব 0 গুলোকে অ্যারের শেষে নিয়ে যেতে হবে, কিন্তু অন্য সংখ্যাগুলোর আপেক্ষিক অবস্থান (relative order) ঠিক রাখতে হবে।
 * শর্ত: অ্যারেটির কপি তৈরি করা যাবে না (In-place করতে হবে)।
 * 
 * Optimal Approach (Two Pointers):
 * আমরা একটি পয়েন্টার (nonZeroIndex) রাখব যা নির্দেশ করবে পরবর্তী non-zero সংখ্যা কোথায় বসবে।
 * আমরা অ্যারেটি ট্রাভার্স করব, এবং যখনই কোনো non-zero (0 নয়) সংখ্যা পাব, সেটিকে nonZeroIndex এর জায়গায় বসিয়ে দেব এবং nonZeroIndex এক বাড়িয়ে দেব।
 * সব non-zero সংখ্যা বসানোর পর, nonZeroIndex থেকে শেষ পর্যন্ত সবগুলো মান 0 করে দেব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি (এবং শেষে 0 বসাচ্ছি)।
 * Space Complexity: O(1) - কোনো অতিরিক্ত স্পেস নেই।
 */