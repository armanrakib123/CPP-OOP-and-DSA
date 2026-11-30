#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int arrayPairSum(vector<int>& nums) {
        // ১. অ্যারেকে সর্ট করা
        sort(nums.begin(), nums.end());
        
        int max_sum = 0;
        
        // ২. প্রতি জোড়ার প্রথম (ছোট) উপাদানটি যোগ করা (index 0, 2, 4...)
        for (int i = 0; i < nums.size(); i += 2) {
            max_sum += nums[i];
        }
        
        return max_sum;
    }
};

int main() {
    vector<int> nums = {1, 4, 3, 2};
    
    Solution sol;
    cout << "Maximized Sum: " << sol.arrayPairSum(nums) << endl; 
    // Output: 4
    // (Sorted: 1, 2, 3, 4. Pairs: (1,2) and (3,4). min(1,2) + min(3,4) = 1 + 3 = 4)
    
    return 0;
}

























/*
 * Problem: 561. Array Partition I (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * `2n` সাইজের একটি অ্যারে দেওয়া আছে। 
 * আপনাকে উপাদানগুলোকে `n` টি জোড়ায় (pairs) ভাগ করতে হবে: `(a1, b1), (a2, b2), ... (an, bn)` 
 * যেন প্রতিটি জোড়ার ছোট মানগুলোর যোগফল `min(ai, bi)` সর্বোচ্চ (maximize) হয়।
 * 
 * Optimal Approach (Sorting):
 * ১. যদি আমরা একটি অনেক বড় সংখ্যার সাথে একটি অনেক ছোট সংখ্যাকে জোড়া করি, 
 *    তবে `min()` ফাংশনের কারণে বড় সংখ্যাটি পুরোপুরি নষ্ট (waste) হয়ে যাবে।
 * ২. তাই বড় সংখ্যাগুলোর অপচয় কমানোর সবচেয়ে ভালো উপায় হলো: 
 *    কাছাকাছি মানের সংখ্যাগুলোকে জোড়া করা (যেমন সবচেয়ে বড়টির সাথে দ্বিতীয় সবচেয়ে বড়টি)।
 * ৩. এর জন্য আমরা অ্যারেকে ছোট থেকে বড় সর্ট করব।
 * ৪. এরপর প্রতি জোড়ার প্রথম উপাদানটি (যা জোড়ার মধ্যে ছোট) যোগ করব। 
 *    অর্থাৎ `index 0, 2, 4, 6...` (জোড় ইনডেক্সগুলো) যোগ করব।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(1)
 */