#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0;
        int right = height.size() - 1;
        int max_area = 0;
        
        while (left < right) {
            // বর্তমান এরিয়া
            int current_area = (right - left) * min(height[left], height[right]);
            max_area = max(max_area, current_area);
            
            // ছোট লাইনটিকে বাদ দেওয়া
            if (height[left] < height[right]) {
                left++;
            } else {
                right--;
            }
        }
        
        return max_area;
    }
};

int main() {
    vector<int> height = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    
    Solution sol;
    cout << "Max Water Container Area: " << sol.maxArea(height) << endl; 
    // Output: 49 (Index 1 and Index 8: width = 7, min height = 7. 7 * 7 = 49)
    
    return 0;
}





















/*
 * Problem: 11. Container With Most Water (LeetCode Medium) - **FAANG Two Pointers Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে যেখানে প্রতিটি মান একটি খাড়া লাইনের (vertical line) উচ্চতা নির্দেশ করে।
 * আপনাকে এমন দুটি লাইন বেছে নিতে হবে, যাদের মধ্যে সবচেয়ে বেশি পরিমাণ পানি (water) ধরে রাখা সম্ভব।
 * Area = (দুটি লাইনের মধ্যবর্তী দূরত্ব) x (দুটি লাইনের মধ্যে ছোটটির উচ্চতা)।
 * 
 * Optimal Approach (Greedy + Two Pointers):
 * ১. দুটি পয়েন্টার নেব: `left = 0` (শুরু) এবং `right = n - 1` (শেষ)। 
 *    এতে করে আমরা সর্বোচ্চ দূরত্ব (width) পাচ্ছি।
 * ২. প্রতি ধাপে এরিয়া ক্যালকুলেট করব: `(right - left) * min(height[left], height[right])` এবং ম্যাক্স এরিয়া সেভ করব।
 * ৩. এরপর কোন পয়েন্টারকে সরাব? 
 *    যেহেতু ছোট লাইনটি পানির উচ্চতা নির্ধারণ করছে, তাই ছোট লাইনটি রেখে দিলে এরিয়া আর বাড়ার কোনো সম্ভাবনা নেই (কারণ দূরত্ব তো কমবেই)।
 *    তাই আমরা ছোট লাইনটিকে বাদ দিয়ে ভেতরের দিকে (যেই পয়েন্টার ছোট তাকে শিফট) যাব (Greedy choice), 
 *    আশায় যে ভেতরে হয়তো আরও লম্বা লাইন পাব যা দূরত্ব কমার ক্ষতি পুষিয়ে দেবে।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */