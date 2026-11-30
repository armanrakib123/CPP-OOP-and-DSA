#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        int left = 0;
        int right = nums.size() - 1;
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (nums[mid] < nums[mid + 1]) {
                left = mid + 1;
            } 
            else {
                right = mid;
            }
        }
        
        return left;
    }
};

int main() {
    vector<int> nums = {1, 2, 1, 3, 5, 6, 4};
    
    Solution sol;
    cout << "Peak element is at index: " << sol.findPeakElement(nums) << endl; 
    // Output: 5 (Value is 6, which is > 5 and > 4)
    
    return 0;
}

























/*
 * Problem: 162. Find Peak Element (LeetCode Medium) - **FAANG Local Maxima**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে। একটি 'Peak' (চূড়া) বলতে বোঝায় এমন একটি উপাদান যা তার উভয় পাশের উপাদানের চেয়ে বড়।
 * যেমন `nums[i-1] < nums[i] > nums[i+1]`।
 * যেকোনো একটি Peak উপাদানের ইনডেক্স রিটার্ন করতে হবে। অ্যারেটি আনসর্টেড (unsorted)।
 * 
 * Optimal Approach (Binary Search on Unsorted Array):
 * যদিও অ্যারে আনসর্টেড, আমরা বাইনারি সার্চ ব্যবহার করতে পারি!
 * ১. `mid` বের করে চেক করব `nums[mid]` এবং `nums[mid+1]` এর মধ্যে সম্পর্ক।
 * ২. যদি `nums[mid] < nums[mid + 1]` হয়, তার মানে আমরা একটি ঊর্ধ্বমুখী ঢালে (upward slope) আছি।
 *    তাই Peak অবশ্যই ডানদিকে আছে। `left = mid + 1`।
 * ৩. যদি `nums[mid] > nums[mid + 1]` হয়, তার মানে আমরা একটি নিম্নমুখী ঢালে (downward slope) আছি।
 *    তাই Peak বামদিকে (অথবা `mid` নিজেই Peak) আছে। `right = mid`।
 * ৪. লুপ ভাঙার পর `left` পয়েন্টারটি Peak এ গিয়ে থামবে।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */