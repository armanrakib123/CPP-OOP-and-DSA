#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    vector<int> sortArrayByParityII(vector<int>& nums) {
        int n = nums.size();
        int even = 0;
        int odd = 1;
        
        while (even < n && odd < n) {
            // যদি জোড় ইনডেক্সে জোড় সংখ্যাই থাকে, তবে পরের জোড় ইনডেক্সে যাও
            if (nums[even] % 2 == 0) {
                even += 2;
            } 
            // যদি বিজোড় ইনডেক্সে বিজোড় সংখ্যাই থাকে, তবে পরের বিজোড় ইনডেক্সে যাও
            else if (nums[odd] % 2 != 0) {
                odd += 2;
            } 
            // যদি দুই জায়গাতেই ভুল সংখ্যা থাকে, সোয়াপ করো
            else {
                swap(nums[even], nums[odd]);
                even += 2;
                odd += 2;
            }
        }
        
        return nums;
    }
};

int main() {
    vector<int> nums = {4, 2, 5, 7};
    
    Solution sol;
    vector<int> res = sol.sortArrayByParityII(nums);
    
    cout << "Sorted By Parity II: ";
    for (int num : res) cout << num << " ";
    cout << endl;
    // Output: 4 5 2 7 (Even indices have even numbers, Odd indices have odd numbers)
    
    return 0;
}























/*
 * Problem: 922. Sort Array By Parity II (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এই প্রবলেমটি আগেরটির মতোই, কিন্তু এখানে একটি নির্দিষ্ট সিরিয়াল (order) মেইনটেইন করতে হবে:
 * "জোড় (even) ইনডেক্সে জোড় সংখ্যা থাকবে এবং বিজোড় (odd) ইনডেক্সে বিজোড় সংখ্যা থাকবে।"
 * 
 * Optimal Approach (Two Pointers for Even and Odd Indices):
 * ১. দুটি পয়েন্টার নেব: `even = 0` (জোড় ইনডেক্সের জন্য) এবং `odd = 1` (বিজোড় ইনডেক্সের জন্য)।
 * ২. `even` পয়েন্টার দিয়ে লুপ চালাব (2 করে বাড়বে: 0, 2, 4...)।
 * ৩. যদি কোনো জোড় ইনডেক্সে বিজোড় সংখ্যা পাওয়া যায়, তবে আমাদের তাকে সরিয়ে একটি জোড় সংখ্যা আনতে হবে।
 * ৪. আমরা `odd` পয়েন্টার দিয়ে খুঁজব কোথায় একটি বিজোড় ইনডেক্সে জোড় সংখ্যা বসে আছে 
 *    (`while (nums[odd] % 2 != 0)` হলে `odd += 2`)।
 * ৫. এরপর ভুল জায়গায় থাকা ওই জোড় এবং বিজোড় সংখ্যা দুটিকে সোয়াপ করে দেব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */