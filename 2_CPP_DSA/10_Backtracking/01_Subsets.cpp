#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void backtrack(int index, vector<int>& nums, vector<int>& current, vector<vector<int>>& result) {
        // Base case: সবগুলো উপাদান প্রসেস করা শেষ
        if (index == nums.size()) {
            result.push_back(current);
            return;
        }
        
        // অপশন ১: বর্তমান উপাদানটি সাবসেটে যোগ করো (Include)
        current.push_back(nums[index]);
        backtrack(index + 1, nums, current, result);
        
        // ব্যাকট্র্যাকিং: আগের অবস্থায় ফিরে যাওয়া (পপ করা)
        current.pop_back();
        
        // অপশন ২: বর্তমান উপাদানটি সাবসেটে যোগ না করা (Exclude)
        backtrack(index + 1, nums, current, result);
    }

public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> current;
        backtrack(0, nums, current, result);
        return result;
    }
};

int main() {
    vector<int> nums = {1, 2, 3};
    
    Solution sol;
    vector<vector<int>> res = sol.subsets(nums);
    
    cout << "Subsets:\n";
    for (auto& subset : res) {
        cout << "[ ";
        for (int n : subset) cout << n << " ";
        cout << "]\n";
    }
    // Output: [1 2 3], [1 2], [1 3], [1], [2 3], [2], [3], []
    
    return 0;
}



















/*
 * Problem: 78. Subsets (LeetCode Medium) - **FAANG Backtracking Base**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে `nums` দেওয়া আছে যার সবগুলো উপাদান ইউনিক (unique)। 
 * আমাদের এর সকল সম্ভাব্য সাবসেট (Power Set) বের করতে হবে।
 * 
 * Optimal Approach (Backtracking / Include-Exclude):
 * ব্যাকট্র্যাকিং এর মূল ভিত্তি হলো সিদ্ধান্ত গ্রহণ। প্রতিটি উপাদানের জন্য আমাদের কাছে দুটি অপশন থাকে:
 * ১. উপাদানটি নেব (Include)
 * ২. উপাদানটি নেব না (Exclude)
 * 
 * ১. আমরা একটি রিকার্সিভ ফাংশন `backtrack(index)` তৈরি করব।
 * ২. যখন `index == nums.size()` হবে, তখন আমরা বর্তমান `current` সাবসেটটি আমাদের `result` এ সেভ করব।
 * ৩. "Include" অপশনের জন্য: আমরা `nums[index]` কে `current` এ পুশ করব, `backtrack(index + 1)` কল করব।
 * ৪. এরপর ব্যাকট্র্যাক করার জন্য `current` থেকে শেষের উপাদানটি পপ (pop_back) করে দেব।
 * ৫. "Exclude" অপশনের জন্য: আমরা কিছু না নিয়েই `backtrack(index + 1)` কল করব।
 * 
 * Time Complexity: O(2^N * N) - মোট 2^N টি সাবসেট এবং প্রতিটি সাবসেট কপি করতে O(N) সময় লাগে।
 * Space Complexity: O(N) - রিকার্সন স্ট্যাক এবং `current` ভেক্টরের জন্য।
 */