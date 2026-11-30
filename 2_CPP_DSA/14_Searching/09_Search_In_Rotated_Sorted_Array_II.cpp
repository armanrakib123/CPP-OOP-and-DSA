#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    bool search(vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size() - 1;
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            
            if (nums[mid] == target) {
                return true;
            }
            
            if (nums[left] == nums[mid] && nums[mid] == nums[right]) {
                left++;
                right--;
                continue;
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
        
        return false;
    }
};

int main() {
    vector<int> nums = {2, 5, 6, 0, 0, 1, 2};
    int target = 0;
    
    Solution sol;
    cout << "Is " << target << " present? " << (sol.search(nums, target) ? "Yes" : "No") << endl; 
    
    return 0;
}


























/*
 * Problem: 81. Search in Rotated Sorted Array II (LeetCode Medium) - **FAANG Duplicates Handling**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি পূর্বের "Search in Rotated Sorted Array" এর মতোই, তবে এখানে অ্যারেতে ডুপ্লিকেট (duplicates) থাকতে পারে!
 * যেমন: [1, 0, 1, 1, 1]
 * 
 * Optimal Approach (Binary Search with Shrinking):
 * ডুপ্লিকেটের কারণে আমরা একটি সমস্যায় পড়ি। 
 * যদি `nums[left] == nums[mid] == nums[right]` হয়, তবে আমরা বুঝতে পারি না কোন অংশটি সর্টেড!
 * যেমন: [1, 0, 1, 1, 1] এর ক্ষেত্রে left=1, mid=1, right=1।
 * 
 * এই সমস্যা সমাধানের জন্য:
 * যখনই আমরা এই অবস্থায় পড়ব, তখন আমরা শুধু `left` কে 1 বাড়াব এবং `right` কে 1 কমাব। 
 * এতে সার্চ স্পেস ছোট হবে (shrink), কিন্তু টার্গেট মিস হবে না (কারণ `nums[mid]` টার্গেট নয় তা আমরা আগেই চেক করেছি)।
 * বাকি লজিক হুবহু আগের প্রবলেমের মতোই থাকবে।
 * 
 * Time Complexity: O(log N) এভারেজ, কিন্তু সবচেয়ে খারাপ ক্ষেত্রে (সবগুলো উপাদান এক হলে) O(N) হতে পারে।
 * Space Complexity: O(1)
 */