#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;


class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        // প্রথম অ্যারের উপাদানগুলো দিয়ে একটি Set তৈরি করছি
        unordered_set<int> set1(nums1.begin(), nums1.end());
        vector<int> result;
        
        // দ্বিতীয় অ্যারে ট্রাভার্স করছি
        for (int num : nums2) {
            // যদি সংখ্যাটি set1 এ থাকে
            if (set1.find(num) != set1.end()) {
                result.push_back(num); // রেজাল্টে যোগ করছি
                set1.erase(num);       // Set থেকে মুছে দিচ্ছি যাতে ডুপ্লিকেট না আসে
            }
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<int> nums1 = {4, 9, 5};
    vector<int> nums2 = {9, 4, 9, 8, 4};
    
    vector<int> result = sol.intersection(nums1, nums2);
    
    cout << "Intersection: [";
    for (int i = 0; i < result.size(); i++) {
        cout << result[i] << (i == result.size() - 1 ? "" : ", ");
    }
    cout << "]" << endl; // Output: [9, 4] বা [4, 9]
    
    return 0;
}





















/*
 * Problem: 349. Intersection of Two Arrays (LeetCode Easy)
 * 
 * Approach & Intuition:
 * দুটি অ্যারে দেওয়া আছে। আমাদের এমন একটি অ্যারে রিটার্ন করতে হবে যেখানে ওই দুটি অ্যারের সাধারণ (common) উপাদানগুলো থাকবে।
 * রিটার্ন করা অ্যারেতে প্রতিটি উপাদান ইউনিক (unique) হতে হবে।
 * 
 * Optimal Approach (Hash Set):
 * আমরা প্রথম অ্যারের (nums1) সবগুলো উপাদানকে একটি Hash Set (unordered_set) এ রাখব। 
 * Set নিজে থেকেই ডুপ্লিকেট মানগুলো সরিয়ে ফেলবে। 
 * এরপর আমরা দ্বিতীয় অ্যারের (nums2) প্রতিটি উপাদানকে Set-এ খুঁজব। 
 * যদি কোনো উপাদান Set-এ পাওয়া যায়, তবে সেটি একটি সাধারণ উপাদান। 
 * সেটিকে আমরা রেজাল্ট অ্যারেতে যোগ করব এবং Set থেকে মুছে ফেলব (যাতে একই উপাদান দুবার রেজাল্টে না আসে)।
 * 
 * Time Complexity: O(m + n) - যেখানে m এবং n হলো দুটি অ্যারের সাইজ।
 * Space Complexity: O(m) - প্রথম অ্যারের উপাদানগুলো Set এ রাখার জন্য।
 */