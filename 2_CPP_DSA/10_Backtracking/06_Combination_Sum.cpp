#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void backtrack(int start, int target, vector<int>& candidates, vector<int>& current, vector<vector<int>>& result) {
        // Base cases
        if (target == 0) {
            result.push_back(current);
            return;
        }
        if (target < 0) {
            return; // টার্গেট পার হয়ে গেলে ফিরে যাও (Pruning)
        }
        
        for (int i = start; i < candidates.size(); i++) {
            current.push_back(candidates[i]);
            
            // যেহেতু একই উপাদান একাধিকবার নেওয়া যায়, তাই start এর জায়গায় i পাঠাচ্ছি
            backtrack(i, target - candidates[i], candidates, current, result);
            
            // Backtrack
            current.pop_back();
        }
    }

public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> result;
        vector<int> current;
        backtrack(0, target, candidates, current, result);
        return result;
    }
};

int main() {
    vector<int> candidates = {2, 3, 6, 7};
    int target = 7;
    
    Solution sol;
    vector<vector<int>> res = sol.combinationSum(candidates, target);
    
    cout << "Combination Sums:\n";
    for (auto& c : res) {
        cout << "[ ";
        for (int x : c) cout << x << " ";
        cout << "]\n";
    }
    // Output: [2 2 3], [7]
    
    return 0;
}



















/*
 * Problem: 39. Combination Sum (LeetCode Medium) - **FAANG Popular**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ডিস্টংক্ট (distinct) নাম্বারের অ্যারে `candidates` এবং একটি `target` দেওয়া আছে।
 * আমাদের এমন সব কম্বিনেশন বের করতে হবে যাদের যোগফল `target` এর সমান।
 * এখানে সবচেয়ে গুরুত্বপূর্ণ শর্ত হলো: একই নাম্বার আপনি যতবার খুশি (unlimited times) ব্যবহার করতে পারবেন।
 * 
 * Optimal Approach (Backtracking):
 * ১. রিকার্সিভ ফাংশনে আমরা `start` ইনডেক্স থেকে লুপ চালাব।
 * ২. যেহেতু একটি সংখ্যা বারবার নেওয়া যায়, তাই `backtrack()` কল করার সময় আমরা `i + 1` এর বদলে `i` ই পাঠাব!
 * ৩. যদি `target == 0` হয়, মানে আমরা সঠিক কম্বিনেশন পেয়েছি।
 * ৪. যদি `target < 0` হয়, মানে যোগফল বড় হয়ে গেছে, তাই আমরা ওই পথ আর এক্সপ্লোর করব না (রিটার্ন করব)।
 * 
 * Time Complexity: O(2^T) - যেখানে T হলো টার্গেট। (এটি একটি আপার বাউন্ড)
 * Space Complexity: O(T) - রিকার্সন স্ট্যাক।
 */