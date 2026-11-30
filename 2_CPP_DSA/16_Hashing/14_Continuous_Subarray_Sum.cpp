#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;


class Solution {
public:
    bool checkSubarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> remainderMap;
        
        // Base case: যোগফল যদি শুরুতেই k এর গুণিতক হয়ে যায়
        remainderMap[0] = -1;
        
        int current_sum = 0;
        
        for (int i = 0; i < nums.size(); i++) {
            current_sum += nums[i];
            
            int remainder = current_sum % k;
            
            // C++ এ নেগেটিভ নাম্বারের মড নেগেটিভ আসতে পারে, তাকে পজিটিভ বানানোর জন্য:
            if (remainder < 0) remainder += k;
            
            if (remainderMap.find(remainder) != remainderMap.end()) {
                // সাব-অ্যারের দৈর্ঘ্য অন্তত ২ হতে হবে
                if (i - remainderMap[remainder] >= 2) {
                    return true;
                }
            } else {
                // শুধুমাত্র প্রথমবার দেখলেই সেভ করো (maximum distance এর জন্য)
                remainderMap[remainder] = i;
            }
        }
        
        return false;
    }
};

int main() {
    vector<int> nums = {23, 2, 4, 6, 7};
    int k = 6;
    
    Solution sol;
    cout << "Has continuous subarray sum? " << (sol.checkSubarraySum(nums, k) ? "Yes" : "No") << endl; 
    // Output: Yes ([2, 4] -> sum = 6, which is a multiple of 6)
    
    return 0;
}

























/*
 * Problem: 523. Continuous Subarray Sum (LeetCode Medium) - **FAANG Modulo Arithmetic + Hashing**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে এবং একটি `k` দেওয়া আছে। 
 * আপনাকে বের করতে হবে এমন কোনো সাব-অ্যারে আছে কিনা যার:
 * ১. সাইজ অন্তত 2 (দৈর্ঘ্য >= 2)।
 * ২. যোগফল `k` এর গুণিতক (multiple of k, অর্থাৎ sum % k == 0)।
 * 
 * Optimal Approach (Prefix Sum Modulo with Hash Map):
 * গণিতের একটি চমৎকার নিয়ম আছে:
 * যদি `prefix_sum[i] % k == prefix_sum[j] % k` হয় (যেখানে i > j), 
 * তবে তাদের মাঝের অংশের যোগফল `(prefix_sum[i] - prefix_sum[j])` অবশ্যই `k` দ্বারা বিভাজ্য হবে!
 * 
 * ১. আমরা একটি Hash Map রাখব যা সেভ করবে: `{remainder : first_seen_index}`।
 * ২. লুপের শুরুতে `map[0] = -1` রাখব (যাতে শুরু থেকেই কোনো সাব-অ্যারে `k` দ্বারা বিভাজ্য হলে সেটি ধরা পড়ে)।
 * ৩. প্রতিটি উপাদানের জন্য `remainder = current_sum % k` বের করব।
 * ৪. যদি `remainder` আগে থেকেই ম্যাপে থাকে:
 *    - আমরা চেক করব ইনডেক্সের দূরত্ব `i - map[remainder] >= 2` কিনা।
 *    - যদি হয়, তবে আমরা আমাদের সাব-অ্যারে পেয়ে গেছি (Return true)।
 * ৫. যদি `remainder` ম্যাপে না থাকে, তবে বর্তমান ইনডেক্স সেভ করব। 
 *    (লক্ষ্যণীয়: আমরা পুরনো ইনডেক্স আপডেট করব না, কারণ আমাদের যত বড় সাব-অ্যারে হবে তত ভালো)।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(min(N, K)) - ম্যাপে সর্বোচ্চ K টি রিমান্ডার থাকতে পারে।
 */