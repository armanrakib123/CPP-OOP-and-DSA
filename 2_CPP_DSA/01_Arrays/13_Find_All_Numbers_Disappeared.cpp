#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

class Solution {
public:
    vector<int> findDisappearedNumbers(vector<int>& nums) {
        vector<int> result;
        
        // Step 1: উপস্থিত সংখ্যাগুলোর সাথে সম্পর্কিত ইনডেক্সগুলোকে নেগেটিভ করে দিচ্ছি
        for (int i = 0; i < nums.size(); i++) {
            // বর্তমান সংখ্যা (abs ব্যবহার করছি কারণ এটি আগে নেগেটিভ হয়ে থাকতে পারে)
            int val = abs(nums[i]); 
            int index = val - 1; // 1-based থেকে 0-based ইনডেক্সে রূপান্তর
            
            // যদি ইনডেক্সের মান পজিটিভ থাকে, তবে তাকে নেগেটিভ করে দিচ্ছি
            if (nums[index] > 0) {
                nums[index] = -nums[index];
            }
        }
        
        // Step 2: যে ইনডেক্সগুলো পজিটিভ রয়ে গেছে, সেগুলোই মিসিং
        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] > 0) {
                result.push_back(i + 1); // ইনডেক্সকে আবার 1-based সংখ্যায় রূপান্তর
            }
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {4, 3, 2, 7, 8, 2, 3, 1};
    
    vector<int> missing = sol.findDisappearedNumbers(nums);
    
    cout << "Disappeared Numbers: [";
    for (int i = 0; i < missing.size(); i++) {
        cout << missing[i] << (i == missing.size() - 1 ? "" : ", ");
    }
    cout << "]" << endl; // Output: [5, 6]
    
    return 0;
}






















/*
 * Problem: 448. Find All Numbers Disappeared in an Array (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি অ্যারেতে 1 থেকে n পর্যন্ত (n হলো অ্যারের সাইজ) সংখ্যা থাকার কথা। 
 * কিছু সংখ্যা দুবার আছে, এবং এর ফলে কিছু সংখ্যা নেই (disappeared)। 
 * আমাদের সেই নিখোঁজ সংখ্যাগুলো খুঁজে বের করতে হবে।
 * শর্ত: O(n) Time এবং O(1) অতিরিক্ত স্পেস (আউটপুট অ্যারে ছাড়া) ব্যবহার করতে হবে।
 * 
 * Optimal Approach (Cyclic Sort / State Modification In-place):
 * আমরা অ্যারের মানগুলোকে ইনডেক্স হিসেবে ব্যবহার করব। 
 * যখনই আমরা কোনো সংখ্যা x পাব, আমরা অ্যারের (x - 1) ইনডেক্সে থাকা সংখ্যাটিকে নেগেটিভ করে দেব 
 * (এটি নির্দেশ করবে যে আমরা x সংখ্যাটি পেয়েছি)। 
 * সবশেষে যে ইনডেক্সগুলোতে পজিটিভ সংখ্যা থাকবে, তার মানে হলো সেই ইনডেক্সের সাথে সম্পর্কিত সংখ্যাগুলো (ইনডেক্স + 1) অ্যারেতে নেই।
 * 
 * Time Complexity: O(n) - দুবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - আউটপুট অ্যারে ছাড়া কোনো অতিরিক্ত স্পেস নেই।
 */