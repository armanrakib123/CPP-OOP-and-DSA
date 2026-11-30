#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    int findBound(vector<int>& nums, int target, bool isFirst) {
        int left = 0;
        int right = nums.size() - 1;
        int ans = -1;
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            
            if (nums[mid] == target) {
                ans = mid;
                if (isFirst) {
                    right = mid - 1;
                } 
                else {
                    left = mid + 1;
                }
            } 
            else if (nums[mid] < target) {
                left = mid + 1;
            } 
            else {
                right = mid - 1;
            }
        }
        
        return ans;
    }

public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int first = findBound(nums, target, true);
        
        if (first == -1) {
            return {-1, -1};
        }
        
        int last = findBound(nums, target, false);
        return {first, last};
    }
};

int main() {
    vector<int> nums = {5, 7, 7, 8, 8, 10};
    int target = 8;
    
    Solution sol;
    vector<int> res = sol.searchRange(nums, target);
    
    cout << "Range of " << target << " is: [" << res[0] << ", " << res[1] << "]" << endl; 
    // Output: [3, 4]
    
    return 0;
}


























/*
 * Problem: 34. Find First and Last Position of Element in Sorted Array (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সর্টেড অ্যারে দেওয়া আছে যেখানে একই উপাদান একাধিকবার থাকতে পারে (duplicates)।
 * একটি `target` এর শুরুর (first) এবং শেষের (last) ইনডেক্স বের করতে হবে O(log N) সময়ে।
 * 
 * Optimal Approach (Binary Search x 2):
 * যেহেতু O(log N) সময় বলা হয়েছে, তাই আমাদের ২ বার বাইনারি সার্চ চালাতে হবে।
 * ১. প্রথম বাইনারি সার্চে First Position বের করব:
 *    - যদি `nums[mid] == target` হয়, তবে আমরা `ans = mid` সেভ করে বামে (`right = mid - 1`) খুঁজব। 
 *      কারণ এর আগেও টার্গেট থাকতে পারে।
 * ২. দ্বিতীয় বাইনারি সার্চে Last Position বের করব:
 *    - যদি `nums[mid] == target` হয়, তবে আমরা `ans = mid` সেভ করে ডানে (`left = mid + 1`) খুঁজব।
 *      কারণ এর পরেও টার্গেট থাকতে পারে।
 * 
 * Time Complexity: O(log N) + O(log N) = O(log N)
 * Space Complexity: O(1)
 */