#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> sub;
        
        for (int num : nums) {
            // যদি sub খালি থাকে বা নতুন নাম্বারটি sub এর শেষেরটির চেয়ে বড় হয়
            if (sub.empty() || num > sub.back()) {
                sub.push_back(num);
            } 
            else {
                // Binary Search: num এর সমান বা ঠিক বড় মানটি খুঁজে রিপ্লেস করা
                auto it = lower_bound(sub.begin(), sub.end(), num);
                *it = num; 
            }
        }
        
        return sub.size();
    }
};

int main() {
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    
    Solution sol;
    cout << "Length of LIS: " << sol.lengthOfLIS(nums) << endl; 
    // Output: 4 (LIS is [2, 3, 7, 101] বা [2, 5, 7, 18])
    
    return 0;
}






















/*
 * Problem: 300. Longest Increasing Subsequence (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে। আমাদের এমন একটি সাবসিকোয়েন্স (Subsequence) বের করতে হবে যা ক্রমান্বয়ে বড় হচ্ছে (Strictly Increasing) এবং যার দৈর্ঘ্য সবচেয়ে বড়।
 * 
 * Optimal Approach (Patience Sorting / Binary Search):
 * যদিও এটি একটি ক্লাসিক DP সমস্যা (O(n^2)), তবে FAANG ইন্টারভিউতে Binary Search এর মাধ্যমে O(N log N) সলিউশন আশা করা হয়।
 * ১. একটি `tails` বা `sub` অ্যারে নেব যা সম্ভাব্য LIS সিকোয়েন্স ট্র্যাক করবে।
 * ২. প্রতিটি নাম্বারের জন্য:
 *    - যদি নাম্বারটি `sub` অ্যারের শেষ নাম্বারের চেয়ে বড় হয়, তবে তাকে সরাসরি `sub` এর শেষে যোগ করব।
 *    - আর যদি ছোট বা সমান হয়, তবে `lower_bound` (Binary Search) ব্যবহার করে `sub` অ্যারেতে এমন একটি মান খুঁজব যা বর্তমান নাম্বারের সমান বা তার চেয়ে ঠিক বড়। এবং সেই মানটিকে বর্তমান নাম্বার দিয়ে রিপ্লেস করব।
 * ৩. রিপ্লেস করার ফলে সাবসিকোয়েন্সের দৈর্ঘ্য কমে না, কিন্তু নতুন ছোট মান যুক্ত হওয়ার ফলে ভবিষ্যতে আরও বড় সাবসিকোয়েন্স পাওয়ার সম্ভাবনা বাড়ে।
 * ৪. শেষে `sub` অ্যারের সাইজই হবে Longest Increasing Subsequence এর দৈর্ঘ্য।
 * 
 * Time Complexity: O(N log N) - N বার Binary Search।
 * Space Complexity: O(N) - `sub` অ্যারের জন্য।
 */