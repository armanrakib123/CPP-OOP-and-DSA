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
            }
            
            if (nums[left] <= nums[mid]) {
                if (target >= nums[left] && target < nums[mid]) {
                    right = mid - 1;
                } else {
                    left = mid + 1; 
                }
            } 
            else {
                if (target > nums[mid] && target <= nums[right]) {
                    left = mid + 1; 
                } else {
                    right = mid - 1; 
                }
            }
        }
        
        return -1;
    }
};

int main() {
    vector<int> nums = {4, 5, 6, 7, 0, 1, 2};
    int target = 0;
    
    Solution sol;
    cout << "Index of " << target << " is: " << sol.search(nums, target) << endl; 
    
    return 0;
}


























/*
 * Problem: 33. Search in Rotated Sorted Array (LeetCode Medium) - **FAANG Core Concept**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি রোটেটেড সর্টেড অ্যারে দেওয়া আছে। এখানে একটি নির্দিষ্ট `target` খুঁজতে হবে।
 * 
 * Optimal Approach (Modified Binary Search):
 * ১. `mid` বের করার পর, অ্যারেটি দুটি ভাগে বিভক্ত হবে। 
 *    মজার বিষয় হলো, এই দুটি ভাগের মধ্যে অন্তত একটি ভাগ অবশ্যই পুরোপুরি সর্টেড হবে!
 * ২. প্রথমে চেক করব `nums[mid] == target` কিনা।
 * ৩. কোন ভাগটি সর্টেড তা যাচাই করা:
 *    - যদি `nums[left] <= nums[mid]` হয়, তবে বাম অংশটি সর্টেড।
 *      এবার চেক করব টার্গেটটি কি এই বাম অংশের রেঞ্জের মধ্যে (`nums[left] <= target < nums[mid]`) আছে? 
 *      যদি থাকে, তবে বামে খুঁজব (`right = mid - 1`)। নইলে ডানে খুঁজব (`left = mid + 1`)।
 *    - যদি `nums[left] > nums[mid]` হয়, তবে ডান অংশটি সর্টেড।
 *      এবার চেক করব টার্গেটটি কি এই ডান অংশের রেঞ্জের মধ্যে (`nums[mid] < target <= nums[right]`) আছে?
 *      যদি থাকে, তবে ডানে খুঁজব (`left = mid + 1`)। নইলে বামে খুঁজব (`right = mid - 1`)।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */