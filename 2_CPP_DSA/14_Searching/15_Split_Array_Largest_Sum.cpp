#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

class Solution {
private:
    bool canSplit(vector<int>& nums, int maxSum, int k) {
        int subarrayCount = 1;
        int currentSum = 0;
        
        for (int num : nums) {
            if (currentSum + num > maxSum) {
                subarrayCount++;
                currentSum = num;
            } else {
                currentSum += num;
            }
        }
        
        return subarrayCount <= k;
    }

public:
    int splitArray(vector<int>& nums, int k) {
        int left = 0;
        int right = 0;
        
        for (int num : nums) {
            left = max(left, num);
            right += num;
        }
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (canSplit(nums, mid, k)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        
        return left;
    }
};

int main() {
    vector<int> nums = {7, 2, 5, 10, 8};
    int k = 2;
    
    Solution sol;
    cout << "Minimized Largest Sum: " << sol.splitArray(nums, k) << endl; 
    // Output: 18 ([7,2,5] -> 14 and [10,8] -> 18. Max is 18)
    
    return 0;
}


























/*
 * Problem: 410. Split Array Largest Sum (LeetCode Hard) - **FAANG Most Asked Binary Search**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে `nums` এবং একটি ইন্টিজার `k` দেওয়া আছে।
 * অ্যারেটিকে `k` টি কন্টিনিউয়াস (consecutive) সাব-অ্যারেতে ভাগ করতে হবে।
 * লক্ষ্য হলো: এমনভাবে ভাগ করা যেন এই `k` টি সাব-অ্যারের যোগফলের মধ্যে যেটি সর্বোচ্চ (Largest Sum), তার মান সর্বনিম্ন (Minimize) হয়।
 * 
 * Optimal Approach (Binary Search on Answer):
 * এটি হুবহু "Capacity To Ship Packages Within D Days" প্রবলেমের লজিক! 
 * (অ্যারে = প্যাকেজ, k = দিন, Largest Sum = ক্যাপাসিটি)।
 * 
 * ১. রেঞ্জ নির্ধারণ:
 *    - সর্বনিম্ন: `max(nums)` (যদি `k == nums.size()` হয়, তবে প্রতিটি উপাদানের জন্য একটি সাব-অ্যারে)।
 *    - সর্বোচ্চ: `sum(nums)` (যদি `k == 1` হয়, তবে পুরো অ্যারে একটি সাব-অ্যারে)।
 * ২. বাইনারি সার্চ চালাব। `mid` কে ধরে নেব আমাদের টার্গেট "Largest Sum"।
 * ৩. `canSplit()` ফাংশন দিয়ে চেক করব: `mid` কে সর্বোচ্চ যোগফল ধরে কি আমরা অ্যারেকে `k` বা তার কম সাব-অ্যারেতে ভাগ করতে পারি?
 * ৪. যদি পারি, তবে `right = mid` (আরও ছোট "Largest Sum" খোঁজার চেষ্টা)।
 * ৫. যদি সাব-অ্যারের সংখ্যা `k` এর চেয়ে বেশি হয়ে যায়, তার মানে আমাদের `mid` (যোগফল) অনেক ছোট ধরা হয়েছে। `left = mid + 1`।
 * 
 * Time Complexity: O(N log(Sum - Max))
 * Space Complexity: O(1)
 */