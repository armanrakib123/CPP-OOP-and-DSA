#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

using namespace std;


class Solution {
private:
    void backtrack(int index, vector<int>& nums, vector<vector<int>>& result) {
        if (index == nums.size()) {
            result.push_back(nums);
            return;
        }
        
        unordered_set<int> used; // একই পজিশনে একই সংখ্যা বারবার বসানো ঠেকানোর জন্য
        
        for (int i = index; i < nums.size(); i++) {
            // যদি সংখ্যাটি এই পজিশনে আগে ব্যবহার করা হয়ে থাকে
            if (used.find(nums[i]) != used.end()) {
                continue;
            }
            
            used.insert(nums[i]);
            
            swap(nums[index], nums[i]);
            backtrack(index + 1, nums, result);
            swap(nums[index], nums[i]); // Backtrack
        }
    }

public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>> result;
        // সর্ট করা বাধ্যতামূলক নয়, তবে ভালো প্র্যাকটিস
        sort(nums.begin(), nums.end());
        backtrack(0, nums, result);
        return result;
    }
};

int main() {
    vector<int> nums = {1, 1, 2};
    
    Solution sol;
    vector<vector<int>> res = sol.permuteUnique(nums);
    
    cout << "Unique Permutations:\n";
    for (auto& p : res) {
        cout << "[ ";
        for (int n : p) cout << n << " ";
        cout << "]\n";
    }
    // Output: [1 1 2], [1 2 1], [2 1 1]
    
    return 0;
}






















/*
 * Problem: 47. Permutations II (LeetCode Medium) - **FAANG Duplicates Handling**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি Permutations I এর মতই, তবে এখানে `nums` এ ডুপ্লিকেট সংখ্যা থাকতে পারে।
 * আমাদের ইউনিক (Unique) পারমুটেশনগুলো বের করতে হবে।
 * 
 * Optimal Approach (Backtracking with Local HashSet):
 * সোয়াপিং মেথডে যদি আমরা একই লেভেলে (একই ইনডেক্সে) একই সংখ্যা একাধিকবার সোয়াপ করি, তবে ডুপ্লিকেট পারমুটেশন তৈরি হবে।
 * ১. তাই আমরা প্রতিবার `backtrack(index)` কলের ভেতরে একটি লোকাল `unordered_set` (hash set) রাখব।
 * ২. লুপ চালানোর সময়, যদি দেখি কোনো সংখ্যা ওই সেটে আগে থেকেই আছে, তবে আমরা সেই সোয়াপটি স্কিপ করব।
 * ৩. যদি না থাকে, তবে সেটে অ্যাড করে সোয়াপ করব এবং সামনে এগোব।
 * 
 * Time Complexity: O(N! * N)
 * Space Complexity: O(N)
 */