#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void backtrack(int index, vector<int>& nums, vector<vector<int>>& result) {
        // Base case: সবগুলো ইনডেক্স পার হয়ে গেলে একটি পারমুটেশন রেডি
        if (index == nums.size()) {
            result.push_back(nums);
            return;
        }
        
        for (int i = index; i < nums.size(); i++) {
            // বর্তমান ইনডেক্সের সাথে i এর সোয়াপ করা
            swap(nums[index], nums[i]);
            
            // পরবর্তী ইনডেক্সের জন্য কল
            backtrack(index + 1, nums, result);
            
            // ব্যাকট্র্যাক: সোয়াপ আগের অবস্থায় ফেরানো
            swap(nums[index], nums[i]);
        }
    }

public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> result;
        backtrack(0, nums, result);
        return result;
    }
};

int main() {
    vector<int> nums = {1, 2, 3};
    
    Solution sol;
    vector<vector<int>> res = sol.permute(nums);
    
    cout << "Permutations:\n";
    for (auto& p : res) {
        cout << "[ ";
        for (int n : p) cout << n << " ";
        cout << "]\n";
    }
    // Output: [1 2 3], [1 3 2], [2 1 3], [2 3 1], [3 2 1], [3 1 2]
    
    return 0;
}


















/*
 * Problem: 46. Permutations (LeetCode Medium) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ডিসটিংক্ট (distinct) নাম্বারের অ্যারে দেওয়া আছে। 
 * আমাদের এর সবগুলো সম্ভাব্য পারমুটেশন (Permutation) বা বিন্যাস বের করতে হবে।
 * 
 * Optimal Approach (Backtracking with Swapping):
 * সাধারণত একটি `visited` অ্যারে নিয়ে পারমুটেশন করা যায়। কিন্তু তার চেয়ে ভালো এবং মেমরি-এফিশিয়েন্ট উপায় হলো **সোয়াপিং (Swapping)**।
 * 
 * ১. `backtrack(index)` ফাংশনে আমরা বর্তমান `index` এর সাথে তার ডানপাশের সবগুলো `i` (index থেকে n-1 পর্যন্ত) এর সোয়াপ করব।
 * ২. সোয়াপ করার পর, পরবর্তী ইনডেক্সের জন্য `backtrack(index + 1)` কল করব।
 * ৩. কল থেকে ফিরে আসার পর (Backtrack), আমরা আবার সোয়াপ করে অ্যারেটিকে আগের অবস্থায় ফিরিয়ে আনব।
 * ৪. যখন `index == nums.size()` হবে, তখন আমরা একটি সম্পূর্ণ পারমুটেশন পেয়ে গেছি।
 * 
 * Time Complexity: O(N! * N) - N! টি পারমুটেশন তৈরি হবে।
 * Space Complexity: O(N) - রিকার্সন স্ট্যাক।
 */