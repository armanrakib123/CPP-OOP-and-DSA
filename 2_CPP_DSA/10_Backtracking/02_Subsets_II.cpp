#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
private:
    void backtrack(int index, vector<int>& nums, vector<int>& current, vector<vector<int>>& result) {
        // প্রতি ধাপের (এমনকি ফাঁকা) সাবসেটগুলো সেভ করব
        result.push_back(current);
        
        for (int i = index; i < nums.size(); i++) {
            // যদি ডুপ্লিকেট হয় এবং সেটি প্রথমবার না হয়, তবে স্কিপ করো
            if (i > index && nums[i] == nums[i - 1]) {
                continue;
            }
            
            current.push_back(nums[i]);       // Include
            backtrack(i + 1, nums, current, result); // Explore
            current.pop_back();               // Backtrack
        }
    }

public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> current;
        
        // ১. সর্টিং (ডুপ্লিকেটগুলো পাশাপাশি আনার জন্য)
        sort(nums.begin(), nums.end());
        
        backtrack(0, nums, current, result);
        
        return result;
    }
};

int main() {
    vector<int> nums = {1, 2, 2};
    
    Solution sol;
    vector<vector<int>> res = sol.subsetsWithDup(nums);
    
    cout << "Subsets with Duplicates:\n";
    for (auto& subset : res) {
        cout << "[ ";
        for (int n : subset) cout << n << " ";
        cout << "]\n";
    }
    // Output: [], [1], [1 2], [1 2 2], [2], [2 2]
    
    return 0;
}


















/*
 * Problem: 90. Subsets II (LeetCode Medium) - **FAANG Duplicates Handling**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এবার আমাদের `nums` অ্যারেতে ডুপ্লিকেট (একই সংখ্যা একাধিকবার) থাকতে পারে।
 * আমাদের এমনভাবে সাবসেটগুলো বের করতে হবে যেন `result` এ কোনো ডুপ্লিকেট সাবসেট না থাকে।
 * 
 * Optimal Approach (Sorting + Backtracking):
 * ১. প্রথমে `nums` অ্যারেকে সর্ট করে নেব। এতে একই সংখ্যাগুলো পাশাপাশি চলে আসবে, যা ডুপ্লিকেট বাদ দিতে সাহায্য করবে।
 * ২. একটি ভিন্ন ব্যাকট্র্যাকিং স্ট্রাকচার ব্যবহার করব। আমরা `index` থেকে শুরু করে বাকি সবগুলো উপাদানের জন্য লুপ চালাব।
 * ৩. লুপের ভেতরে চেক করব: `if (i > index && nums[i] == nums[i-1]) continue;` 
 *    এর মানে হলো, যদি একই লেভেলে (same depth) আমরা আগের মতো একই সংখ্যা পাই, তবে তা স্কিপ (skip) করব।
 * ৪. এই লুপভিত্তিক অ্যাপ্রোচটি ডুপ্লিকেট হ্যান্ডেল করার জন্য সবচেয়ে ভালো (Include-Exclude এর চেয়ে)।
 * 
 * Time Complexity: O(2^N * N)
 * Space Complexity: O(N)
 */