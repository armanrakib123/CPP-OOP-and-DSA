#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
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
        
        return left;
    }
};

int main() {
    vector<int> nums = {1, 3, 5, 6};
    
    Solution sol;
    cout << "Insert position of 5: " << sol.searchInsert(nums, 5) << endl; 
    cout << "Insert position of 2: " << sol.searchInsert(nums, 2) << endl;
    cout << "Insert position of 7: " << sol.searchInsert(nums, 7) << endl; 
    
    return 0;
}



















/*
 * Problem: 35. Search Insert Position (LeetCode Easy) - **FAANG Lower Bound**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সর্টেড অ্যারে এবং একটি টার্গেট দেওয়া আছে। 
 * যদি টার্গেটটি থাকে, তবে তার ইনডেক্স রিটার্ন করো। 
 * যদি না থাকে, তবে সেটি ইনসার্ট করলে যে পজিশনে বসবে (সর্টেড অর্ডার ঠিক রেখে), সেই ইনডেক্স রিটার্ন করো।
 * 
 * Optimal Approach (Binary Search):
 * এটি মূলত C++ এর `lower_bound` এর ইমপ্লিমেন্টেশন।
 * ১. বাইনারি সার্চ চালাব।
 * ২. যদি `nums[mid] == target` হয়, তবে `mid` রিটার্ন করব।
 * ৩. যদি টার্গেট না পাওয়া যায়, তবে লুপ শেষে `left` পয়েন্টারটি ঠিক সেই পজিশনে গিয়ে থামবে 
 *    যেখানে টার্গেটটি বসা উচিত। 
 *    (কারণ লুপ ভাঙার শর্ত হলো `left > right`, অর্থাৎ `left` টার্গেটের চেয়ে বড় বা সমান প্রথম উপাদানে গিয়ে থামে)।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */