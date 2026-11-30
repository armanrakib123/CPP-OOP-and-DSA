#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        k = k % n; // k যদি n এর চেয়ে বড় হয়
        
        // 1. পুরো অ্যারে উল্টে দিচ্ছি
        reverse(nums.begin(), nums.end());
        
        // 2. প্রথম k টি উপাদান উল্টে দিচ্ছি
        reverse(nums.begin(), nums.begin() + k);
        
        // 3. বাকি n - k টি উপাদান উল্টে দিচ্ছি
        reverse(nums.begin() + k, nums.end());
    }
};

int main() {
    Solution sol;
    vector<int> nums = {1, 2, 3, 4, 5, 6, 7};
    int k = 3;
    
    sol.rotate(nums, k);
    
    cout << "Rotated Array: [";
    for (int i = 0; i < nums.size(); i++) {
        cout << nums[i] << (i == nums.size() - 1 ? "" : ", ");
    }
    cout << "]" << endl; // Output: [5, 6, 7, 1, 2, 3, 4]
    
    return 0;
}





















/*
 * Problem: 189. Rotate Array (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি অ্যারেকে ডানদিকে (right) k বার রোটেট বা ঘোরাতে হবে।
 * 
 * Optimal Approach (Reverse Array):
 * আমরা O(1) স্পেসে এই কাজ করতে পারি সম্পূর্ণ অ্যারেকে তিন ধাপে রিভার্স (উল্টে) করার মাধ্যমে:
 * ১. প্রথমে পুরো অ্যারেটি রিভার্স করব।
 * ২. এরপর প্রথম k টি উপাদান রিভার্স করব।
 * ৩. সবশেষে বাকি (n - k) টি উপাদান রিভার্স করব।
 * 
 * Note: k এর মান অ্যারের সাইজ (n) এর চেয়ে বড় হতে পারে, তাই আমরা k = k % n করে নেব।
 * 
 * Time Complexity: O(n) - রিভার্স করার জন্য সব উপাদানকে একবার ভিজিট করা হয়।
 * Space Complexity: O(1) - ইন-প্লেস সমাধান।
 */