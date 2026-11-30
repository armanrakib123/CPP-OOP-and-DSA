#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int minIncrementForUnique(vector<int>& nums) {
        if (nums.empty()) return 0;
        
        sort(nums.begin(), nums.end());
        
        int increments = 0;
        
        for (int i = 1; i < nums.size(); i++) {
            // যদি বর্তমান সংখ্যাটি আগেরটির সমান বা ছোট হয়
            if (nums[i] <= nums[i - 1]) {
                // একে আগেরটির চেয়ে ১ বড় হতে হবে
                int target = nums[i - 1] + 1;
                
                increments += (target - nums[i]);
                nums[i] = target; // সংখ্যাটিকে আপডেট করে দেওয়া
            }
        }
        
        return increments;
    }
};

int main() {
    vector<int> nums = {3, 2, 1, 2, 1, 7};
    
    Solution sol;
    cout << "Min Increments: " << sol.minIncrementForUnique(nums) << endl; 
    // Output: 6 
    // Sorted: [1, 1, 2, 2, 3, 7] -> Unique: [1, 2, 3, 4, 5, 7]
    
    return 0;
}
























/*
 * Problem: 945. Minimum Increment to Make Array Unique (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে দেওয়া আছে। আপনি যেকোনো উপাদানকে 1 করে বৃদ্ধি (increment) করতে পারেন।
 * অ্যারের সবগুলো উপাদানকে ইউনিক (unique) বা আলাদা বানাতে সর্বনিম্ন কয়টি increment করতে হবে?
 * 
 * Optimal Approach (Greedy with Sorting):
 * ১. প্রথমে অ্যারেকে ছোট থেকে বড় সর্ট করব। 
 * ২. এরপর লুপ চালিয়ে দেখব বর্তমান সংখ্যাটি কি আগের সংখ্যার চেয়ে ছোট বা সমান?
 * ৩. যদি ছোট বা সমান হয়, তার মানে এখানে ডুপ্লিকেট আছে অথবা এটি আগেরগুলোর রেঞ্জে পড়ে গেছে।
 * ৪. একে ইউনিক করতে হলে এর মান ঠিক আগেরটির চেয়ে অন্তত 1 বেশি হতে হবে। 
 *    অর্থাৎ `target = nums[i-1] + 1`।
 * ৫. Increments লাগবে: `target - nums[i]`। 
 *    এবং সংখ্যাটিকে আপডেট করে `target` বানিয়ে দেব: `nums[i] = target`।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(1) (বা O(log N) সর্টিং এর জন্য)।
 */