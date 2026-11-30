#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;


class Solution {
public:
    vector<int> intersect(vector<int>& nums1, vector<int>& nums2) {
        // সব সময় ছোট অ্যারেটি ম্যাপে রাখলে স্পেস কম লাগে (অপ্টিমাইজেশন)
        if (nums1.size() > nums2.size()) {
            return intersect(nums2, nums1);
        }
        
        unordered_map<int, int> countMap;
        for (int num : nums1) {
            countMap[num]++;
        }
        
        vector<int> result;
        for (int num : nums2) {
            // যদি উপাদানটি কমন হয় এবং এখনও কাউন্ট বাকি থাকে
            if (countMap.find(num) != countMap.end() && countMap[num] > 0) {
                result.push_back(num);
                countMap[num]--; // একবার নেওয়া হয়ে গেছে, তাই কাউন্ট কমাও
            }
        }
        
        return result;
    }
};

int main() {
    vector<int> nums1 = {4, 9, 5};
    vector<int> nums2 = {9, 4, 9, 8, 4};
    
    Solution sol;
    vector<int> res = sol.intersect(nums1, nums2);
    
    cout << "Intersection II: ";
    for (int num : res) cout << num << " ";
    cout << endl;
    // Output: 4 9 (4 এবং 9 একবার করেই কমন আছে)
    
    return 0;
}





























/*
 * Problem: 350. Intersection of Two Arrays II (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আগের প্রবলেমের মতই, কিন্তু এখানে শর্ত হলো: 
 * যদি কোনো কমন উপাদান একাধিকবার (ডুপ্লিকেট) থাকে, তবে রেজাল্টেও তাকে ততবারই রাখতে হবে 
 * যতোবার সে দুই অ্যারেতেই কমন আছে।
 * 
 * Optimal Approach (Hash Map for Counting):
 * ১. `nums1` এর জন্য একটি ম্যাপ `countMap` বানাব, যা প্রতিটি উপাদানের ফ্রিকোয়েন্সি (count) সেভ করবে।
 * ২. এরপর `nums2` এর উপর লুপ চালাব এবং চেক করব উপাদানটি ম্যাপে আছে কিনা এবং তার কাউন্ট `> 0` কিনা।
 * ৩. যদি থাকে, তবে সেটি রেজাল্টে যোগ করব এবং ম্যাপ থেকে তার কাউন্ট ১ কমিয়ে দেব 
 *    (`countMap[num]--`)। এটি নিশ্চিত করে যে কমন উপাদানগুলো নির্দিষ্ট সংখ্যক বারই নেওয়া হচ্ছে।
 * 
 * Time Complexity: O(N + M)
 * Space Complexity: O(min(N, M)) - ছোট অ্যারেটিকে ম্যাপে রাখলে মেমরি বাঁচে।
 */