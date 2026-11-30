#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size() - 1;
        
        while (left <= right) {
            int mid = left + (right - left) / 2; 
            
            if (nums[mid] == target) {
                return mid; 
            } else if (nums[mid] < target) {
                left = mid + 1; 
            } else {
                right = mid - 1; 
            }
        }
        
        return -1; 
    }
};

int main() {
    vector<int> nums = {-1, 0, 3, 5, 9, 12};
    int target = 9;
    
    Solution sol;
    cout << "Index of " << target << " is: " << sol.search(nums, target) << endl; 
    
    return 0;
}





















//Vector হলো এমন একটি dynamic array, যার element-এর সংখ্যা প্রয়োজন অনুযায়ী বাড়ানো বা কমানো যায়।

/*
 * Problem: 704. Binary Search (LeetCode Easy) - **FAANG Search Base**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সর্টেড (sorted) অ্যারে দেওয়া আছে। একটি টার্গেট ভ্যালু খুঁজতে হবে।
 * যেহেতু অ্যারেটি সর্টেড, আমরা লিনিয়ার সার্চ (O(N)) এর বদলে বাইনারি সার্চ (O(log N)) ব্যবহার করতে পারি।
 * 
 * Optimal Approach:
 * ১. `left` এবং `right` পয়েন্টার নেব।
 * ২. মিডল ইনডেক্স বের করব: `mid = left + (right - left) / 2` 
 *    (এভাবে লিখলে `(left + right) / 2` এর মতো ওভারফ্লো হওয়ার ভয় থাকে না)।
 * ৩. যদি `nums[mid] == target` হয়, তবে ইনডেক্স রিটার্ন করব।
 * ৪. যদি `nums[mid] < target` হয়, তার মানে টার্গেট ডানদিকে আছে, তাই `left = mid + 1`।
 * ৫. যদি `nums[mid] > target` হয়, তার মানে টার্গেট বামদিকে আছে, তাই `right = mid - 1`।
 * 
 * Time Complexity: O(log N) - প্রতি ধাপে সার্চ স্পেস অর্ধেক হয়ে যাচ্ছে।
 * Space Complexity: O(1)
 */