#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        // আউটপুট অ্যারে তৈরি করছি এবং প্রাথমিকভাবে সবগুলো মান 1 রাখছি
        vector<int> result(n, 1); 
        
        // Phase 1: বাম দিকের গুণফল (Prefix Product)
        int leftProduct = 1; // শুরুতে বাম দিকের গুণফল 1
        for (int i = 0; i < n; i++) {
            // রেজাল্টে বর্তমান বাম দিকের গুণফল বসাচ্ছি
            result[i] = leftProduct; 
            // পরবর্তী ইনডেক্সের জন্য বাম দিকের গুণফল আপডেট করছি (বর্তমান সংখ্যা গুণ করে)
            leftProduct *= nums[i]; 
        }
        
        // Phase 2: ডান দিকের গুণফল (Suffix Product)
        int rightProduct = 1; // শুরুতে ডান দিকের গুণফল 1
        for (int i = n - 1; i >= 0; i--) {
            // রেজাল্টের সাথে ডান দিকের গুণফল গুণ করে দিচ্ছি
            result[i] *= rightProduct; 
            // পরবর্তী (বামের) ইনডেক্সের জন্য ডান দিকের গুণফল আপডেট করছি
            rightProduct *= nums[i]; 
        }
        
        // চূড়ান্ত রেজাল্ট রিটার্ন করছি
        return result;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {1, 2, 3, 4};
    
    // ফাংশন কল করছি
    vector<int> result = sol.productExceptSelf(nums);
    
    // রেজাল্ট প্রিন্ট করছি
    cout << "Product Except Self: [";
    for (int i = 0; i < result.size(); i++) {
        cout << result[i] << (i == result.size() - 1 ? "" : ", ");
    }
    cout << "]" << endl; // Output: [24, 12, 8, 6]
    
    return 0;
}



















/*
 * Problem: 238. Product of Array Except Self (LeetCode Medium)
 * 
 * Approach & Intuition:
 * আমাদের এমন একটি অ্যারে রিটার্ন করতে হবে যার i-তম উপাদানের মান হবে মূল অ্যারের i বাদে বাকি সব উপাদানের গুণফল।
 * শর্ত হলো: Division (ভাগ) ব্যবহার করা যাবে না এবং Time Complexity O(n) হতে হবে।
 * 
 * Optimal Approach: 
 * যেকোনো ইনডেক্স i এর জন্য গুণফল = (i এর বাম দিকের সব সংখ্যার গুণফল) * (i এর ডান দিকের সব সংখ্যার গুণফল)
 * আমরা দুটি পাসে এই কাজ করতে পারি:
 * 1. প্রথমে বাম থেকে ডান দিকে গিয়ে বামের গুণফলগুলো (prefix product) রেজাল্ট অ্যারেতে সংরক্ষণ করব।
 * 2. এরপর ডান থেকে বাম দিকে এসে ডানের গুণফল (suffix product) হিসাব করব এবং রেজাল্ট অ্যারের সাথে গুণ করে দেব।
 * 
 * Time Complexity: O(n) - অ্যারেটি দুবার ট্রাভার্স করছি (n + n = 2n -> O(n))।
 * Space Complexity: O(1) - আউটপুট অ্যারে ছাড়া আমরা কোনো অতিরিক্ত স্পেস ব্যবহার করিনি।
 */