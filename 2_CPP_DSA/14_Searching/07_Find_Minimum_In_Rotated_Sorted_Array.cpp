#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int findMin(vector<int>& nums) {
        int left = 0;
        int right = nums.size() - 1;
        if (nums[left] <= nums[right]) {
            return nums[left];
        }
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (nums[mid] > nums[right]) {
                left = mid + 1;
            } 
            else {
                right = mid;
            }
        }
        
        return nums[left];
    }
};

int main() {
    vector<int> nums = {3, 4, 5, 1, 2};
    
    Solution sol;
    cout << "Minimum element is: " << sol.findMin(nums) << endl; 
    
    return 0;
}




























/*
 * Problem: 153. Find Minimum in Rotated Sorted Array (LeetCode Medium) - **FAANG Concept**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সর্টেড অ্যারে দেওয়া আছে, যেটিকে কয়েকবার রোটেট (rotate) করা হয়েছে। 
 * যেমন: [0,1,2,4,5,6,7] রোটেট হয়ে [4,5,6,7,0,1,2] হতে পারে।
 * এই অ্যারে থেকে সর্বনিম্ন (minimum) মানটি বের করতে হবে O(log N) সময়ে।
 * 
 * Optimal Approach (Binary Search):
 * একটি রোটেটেড সর্টেড অ্যারে আসলে দুটি সর্টেড অংশের (sub-arrays) সমষ্টি।
 * সর্বনিম্ন মানটি হলো সেই পয়েন্ট, যেখান থেকে রোটেশন শুরু হয়েছে (যাকে "Inflection Point" ও বলে)।
 * ১. আমরা `mid` বের করব।
 * ২. যদি `nums[mid] > nums[right]` হয়, তার মানে `mid` টি প্রথম (বড়) সর্টেড অংশে আছে। 
 *    তাই সর্বনিম্ন মানটি অবশ্যই ডানদিকে আছে। `left = mid + 1`।
 * ৩. যদি `nums[mid] <= nums[right]` হয়, তার মানে `mid` টি দ্বিতীয় (ছোট) সর্টেড অংশে আছে বা নিজেই সর্বনিম্ন।
 *    তাই আমরা বামদিকে খুঁজব, কিন্তু `mid` কে বাদ দেব না। `right = mid`।
 * ৪. লুপ ভাঙার পর `left` পয়েন্টারটি সর্বনিম্ন মানে পয়েন্ট করবে।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */