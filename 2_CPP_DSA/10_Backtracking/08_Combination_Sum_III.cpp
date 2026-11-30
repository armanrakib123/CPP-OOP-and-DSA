#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void backtrack(int start, int k, int n, vector<int>& current, vector<vector<int>>& result) {
        // Base Cases
        if (k == 0 && n == 0) {
            result.push_back(current);
            return;
        }
        if (k == 0 || n < 0) {
            return;
        }
        
        // 1 থেকে 9 পর্যন্ত ফিক্সড রেঞ্জ
        for (int i = start; i <= 9; i++) {
            if (i > n) break; // Pruning
            
            current.push_back(i);
            
            // সংখ্যা ১টি নেওয়া হলো (k-1) এবং টার্গেট কমল (n-i)
            backtrack(i + 1, k - 1, n - i, current, result);
            
            current.pop_back(); // Backtrack
        }
    }

public:
    vector<vector<int>> combinationSum3(int k, int n) {
        vector<vector<int>> result;
        vector<int> current;
        backtrack(1, k, n, current, result);
        return result;
    }
};

int main() {
    int k = 3, n = 7;
    
    Solution sol;
    vector<vector<int>> res = sol.combinationSum3(k, n);
    
    cout << "Combination Sum III:\n";
    for (auto& c : res) {
        cout << "[ ";
        for (int x : c) cout << x << " ";
        cout << "]\n";
    }
    // Output: [1 2 4]
    
    return 0;
}



















/*
 * Problem: 216. Combination Sum III (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের 1 থেকে 9 পর্যন্ত সংখ্যাগুলো ব্যবহার করে `k` টি সংখ্যার একটি কম্বিনেশন তৈরি করতে হবে, 
 * যেন তাদের যোগফল `n` এর সমান হয়। একটি সংখ্যা শুধু একবারই ব্যবহার করা যাবে।
 * 
 * Optimal Approach (Backtracking):
 * এটি "Combinations" (Problem 77) এর লজিক। 
 * ১. আমরা ১ থেকে ৯ পর্যন্ত লুপ চালাব।
 * ২. `k` এবং `n` (target) দুটোই কমতে থাকবে। 
 * ৩. Base Case: 
 *    - যদি `k == 0` এবং `n == 0` হয়, তবে আমরা সঠিক কম্বিনেশন পেয়েছি।
 *    - যদি `k == 0` হয় কিন্তু `n != 0` (বা তদ্বিপরীত), তবে পথটি ভুল, রিটার্ন করব।
 * ৪. Pruning: যদি বর্তমান সংখ্যা `i` টার্গেট `n` এর চেয়ে বড় হয়, তবে ব্রেক করব।
 * 
 * Time Complexity: O(C(9, k)) - যা খুব ছোট (সর্বোচ্চ C(9, 9) = 1)। তাই এটি O(1) এর মতোই।
 * Space Complexity: O(k) - রিকার্সন স্ট্যাক।
 */