#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    void wiggleSort(vector<int>& nums) {
        for (int i = 1; i < nums.size(); i++) {
            // যদি বিজোড় ইনডেক্স হয় (Peak হতে হবে)
            if (i % 2 == 1) {
                if (nums[i] < nums[i - 1]) {
                    swap(nums[i], nums[i - 1]);
                }
            } 
            // যদি জোড় ইনডেক্স হয় (Valley হতে হবে)
            else {
                if (nums[i] > nums[i - 1]) {
                    swap(nums[i], nums[i - 1]);
                }
            }
        }
    }
};

int main() {
    vector<int> nums = {3, 5, 2, 1, 6, 4};
    
    Solution sol;
    sol.wiggleSort(nums);
    
    cout << "Wiggle Sorted Array: ";
    for (int num : nums) cout << num << " ";
    cout << endl;
    // Output: 3 5 1 6 2 4 (বা অন্য কোনো ভ্যালিড wiggle)
    
    return 0;
}






















/*
 * Problem: 280. Wiggle Sort (LeetCode Medium - Premium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে। একে এমনভাবে সর্ট করতে হবে যেন:
 * `nums[0] <= nums[1] >= nums[2] <= nums[3]...` 
 * (অর্থাৎ ছোট, বড়, ছোট, বড় - এভাবে পাহাড়ের মতো উঁচু-নিচু বা Wiggle হবে)।
 * 
 * Suboptimal Approach (Sorting):
 * অ্যারেকে সর্ট করে জোড়ায় জোড়ায় সোয়াপ করা (Time: O(N log N))।
 * 
 * Optimal Approach (One Pass Greedy):
 * আমরা লুপ চালাব এবং ইনডেক্স `i` এর জন্য শর্ত চেক করব:
 * ১. যদি `i` বিজোড় (odd) হয়: তবে এটি পাহাড়ের চূড়া (Peak)। 
 *    এর মান অবশ্যই আগের উপাদান `nums[i-1]` এর চেয়ে বড় বা সমান হতে হবে।
 *    যদি ছোট হয়, তবে সোয়াপ করব।
 * ২. যদি `i` জোড় (even) হয়: তবে এটি উপত্যকা (Valley)। 
 *    এর মান অবশ্যই আগের উপাদান `nums[i-1]` এর চেয়ে ছোট বা সমান হতে হবে।
 *    যদি বড় হয়, তবে সোয়াপ করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */