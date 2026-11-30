#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
private:
    void backtrack(int start, int target, vector<int>& candidates, vector<int>& current, vector<vector<int>>& result) {
        if (target == 0) {
            result.push_back(current);
            return;
        }
        
        for (int i = start; i < candidates.size(); i++) {
            // Pruning: যদি সংখ্যাটি টার্গেটের চেয়ে বড় হয়, আর খোঁজার দরকার নেই
            if (candidates[i] > target) break;
            
            // ডুপ্লিকেট স্কিপ করা
            if (i > start && candidates[i] == candidates[i - 1]) {
                continue;
            }
            
            current.push_back(candidates[i]);
            
            // প্রতিটি সংখ্যা ১ বারই নেওয়া যাবে, তাই i + 1
            backtrack(i + 1, target - candidates[i], candidates, current, result);
            
            current.pop_back(); // Backtrack
        }
    }

public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        vector<vector<int>> result;
        vector<int> current;
        
        // সর্টিং খুবই জরুরি ডুপ্লিকেট বাদ দেওয়ার জন্য
        sort(candidates.begin(), candidates.end());
        
        backtrack(0, target, candidates, current, result);
        return result;
    }
};

int main() {
    vector<int> candidates = {10, 1, 2, 7, 6, 1, 5};
    int target = 8;
    
    Solution sol;
    vector<vector<int>> res = sol.combinationSum2(candidates, target);
    
    cout << "Unique Combination Sums:\n";
    for (auto& c : res) {
        cout << "[ ";
        for (int x : c) cout << x << " ";
        cout << "]\n";
    }
    // Output: [1 1 6], [1 2 5], [1 7], [2 6]
    
    return 0;
}

























/*
 * Problem: 40. Combination Sum II (LeetCode Medium) - **FAANG Duplicates Variation**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি Combination Sum I এর মতোই, তবে এখানে ২টি পার্থক্য আছে:
 * ১. `candidates` অ্যারেতে ডুপ্লিকেট সংখ্যা থাকতে পারে।
 * ২. প্রতিটি সংখ্যা একটি কম্বিনেশনে মাত্র ১ বার ব্যবহার করা যাবে (Unlimited times নয়)।
 * আমাদের ইউনিক (Unique) কম্বিনেশনগুলো বের করতে হবে।
 * 
 * Optimal Approach (Sorting + Backtracking):
 * এটি মূলত "Subsets II" এর লজিকের সাথে "Combination Sum" এর মিক্স।
 * ১. প্রথমে `candidates` অ্যারেকে সর্ট করে নেব।
 * ২. লুপের ভেতরে ডুপ্লিকেট স্কিপ করব: `if (i > start && candidates[i] == candidates[i - 1]) continue;`
 * ৩. যেহেতু একই সংখ্যা বারবার নেওয়া যাবে না, তাই পরের রিকার্সিভ কলে `i + 1` পাঠাব।
 * ৪. যদি সংখ্যাটি `target` এর চেয়ে বড় হয়, তবে লুপ ওখানেই `break` করে দেব (কারণ অ্যারে সর্ট করা আছে, পরের সংখ্যাগুলো আরও বড় হবে)।
 * 
 * Time Complexity: O(2^N)
 * Space Complexity: O(N)
 */