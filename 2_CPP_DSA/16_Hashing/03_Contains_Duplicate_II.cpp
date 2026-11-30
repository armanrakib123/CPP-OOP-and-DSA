#include <iostream>
#include <vector>
#include <unordered_map>
#include <cmath>

using namespace std;


class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_map<int, int> num_to_index;
        
        for (int i = 0; i < nums.size(); i++) {
            // যদি সংখ্যাটি আগে থেকেই ম্যাপে থাকে
            if (num_to_index.find(nums[i]) != num_to_index.end()) {
                // দূরত্ব চেক করো
                if (i - num_to_index[nums[i]] <= k) {
                    return true;
                }
            }
            // সব সময় লেটেস্ট ইনডেক্স দিয়ে আপডেট করো
            num_to_index[nums[i]] = i;
        }
        
        return false;
    }
};

int main() {
    vector<int> nums = {1, 2, 3, 1};
    int k = 3;
    
    Solution sol;
    cout << "Contains Nearby Duplicate: " << (sol.containsNearbyDuplicate(nums, k) ? "True" : "False") << endl; 
    // Output: True (Index 0 and 3. |0-3| = 3 <= 3)
    
    return 0;
}

























/*
 * Problem: 219. Contains Duplicate II (LeetCode Easy) - **FAANG Sliding Window / Hash Map**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে `nums` এবং একটি ইন্টিজার `k` দেওয়া আছে। 
 * যদি এমন দুটি আলাদা ইনডেক্স `i` এবং `j` থাকে যেন `nums[i] == nums[j]` এবং `abs(i - j) <= k` হয়, 
 * তবে `true` রিটার্ন করো।
 * অর্থাৎ, ডুপ্লিকেট থাকতে হবে এবং তাদের মাঝের দূরত্ব (distance) `k` এর বেশি হতে পারবে না।
 * 
 * Optimal Approach (Hash Map):
 * ১. একটি ম্যাপ (Hash Map) `num_to_index` নেব যা `{number: latest_index}` সেভ করবে।
 * ২. অ্যারের উপর লুপ চালাব।
 * ৩. যদি বর্তমান উপাদান `nums[i]` আগে থেকেই ম্যাপে থাকে:
 *    - আমরা চেক করব তাদের ইনডেক্সের দূরত্ব: `i - num_to_index[nums[i]] <= k` কিনা।
 *    - যদি শর্ত পূরণ হয়, তবে `true` রিটার্ন করব।
 * ৪. শর্ত পূরণ না হলে, আমরা ম্যাপের ভ্যালুটি আপডেট করে দেব 
 *    `num_to_index[nums[i]] = i` (যাতে পরবর্তী ডুপ্লিকেটের জন্য লেটেস্ট ইনডেক্সটা কাজে লাগে)।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 * (বিকল্পভাবে, O(k) স্পেসে একটি Sliding Window + Hash Set দিয়েও করা যায়)।
 */