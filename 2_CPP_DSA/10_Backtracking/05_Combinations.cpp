#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void backtrack(int start, int n, int k, vector<int>& current, vector<vector<int>>& result) {
        // Base case: যদি k টি সংখ্যা নেওয়া হয়ে যায়
        if (current.size() == k) {
            result.push_back(current);
            return;
        }
        
        // Pruning: i এর ম্যাক্সিমাম ভ্যালু লিমিট করা
        for (int i = start; i <= n - (k - current.size()) + 1; i++) {
            current.push_back(i);
            
            backtrack(i + 1, n, k, current, result);
            
            current.pop_back(); // Backtrack
        }
    }

public:
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> result;
        vector<int> current;
        backtrack(1, n, k, current, result);
        return result;
    }
};

int main() {
    int n = 4, k = 2;
    
    Solution sol;
    vector<vector<int>> res = sol.combine(n, k);
    
    cout << "Combinations of size " << k << " from 1 to " << n << ":\n";
    for (auto& c : res) {
        cout << "[ ";
        for (int x : c) cout << x << " ";
        cout << "]\n";
    }
    // Output: [1 2], [1 3], [1 4], [2 3], [2 4], [3 4]
    
    return 0;
}
























/*
 * Problem: 77. Combinations (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি সংখ্যা `n` এবং `k` দেওয়া আছে। 
 * 1 থেকে `n` পর্যন্ত সংখ্যাগুলো থেকে ঠিক `k` সাইজের সম্ভাব্য সব কম্বিনেশন (Combinations) বের করতে হবে।
 * 
 * Optimal Approach (Backtracking / Loop-based):
 * এটি হুবহু `Subsets` এর মতই, তবে আমাদের শুধু সেই সাবসেটগুলোই রাখতে হবে যাদের সাইজ ঠিক `k`।
 * ১. একটি রিকার্সিভ ফাংশন তৈরি করব যা `start` থেকে `n` পর্যন্ত লুপ চালাবে।
 * ২. বর্তমান `current` ভেক্টরের সাইজ যদি `k` হয়ে যায়, তখন তাকে `result` এ পুশ করে রিটার্ন করব।
 * ৩. লুপের ভেতরে সংখ্যাটি `current` এ পুশ করব, `backtrack(i + 1)` কল করব এবং ফিরে এসে পপ (ব্যাকট্র্যাক) করব।
 * 
 * Optimization: 
 * যদি আমাদের আরও (k - current.size()) টি সংখ্যা দরকার হয়, কিন্তু `n - i + 1` (বাকি থাকা সংখ্যা) তার চেয়ে কম হয়, 
 * তবে আমরা লুপ আগে থেকেই ব্রেক করতে পারি (Pruning)।
 * 
 * Time Complexity: O(k * C(n, k))
 * Space Complexity: O(k)
 */