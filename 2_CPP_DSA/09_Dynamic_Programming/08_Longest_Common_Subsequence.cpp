#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;


class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.length();
        int n = text2.length();
        
        // DP Table Initialization (m+1 x n+1) all 0s
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                // যদি অক্ষর মিলে যায়
                if (text1[i - 1] == text2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1]; // ডায়াগোনাল (Diagonal)
                } 
                // যদি না মেলে
                else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]); // Top vs Left
                }
            }
        }
        
        return dp[m][n];
    }
};

int main() {
    string text1 = "abcde";
    string text2 = "ace";
    
    Solution sol;
    cout << "Longest Common Subsequence Length: " << sol.longestCommonSubsequence(text1, text2) << endl; 
    // Output: 3 (The LCS is "ace")
    
    return 0;
}

























/*
 * Problem: 1143. Longest Common Subsequence (LeetCode Medium) - **FAANG 2D DP Core**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `text1` এবং `text2` দেওয়া আছে। তাদের মধ্যে Longest Common Subsequence (LCS) এর দৈর্ঘ্য বের করতে হবে।
 * সাবসিকোয়েন্স মানে হলো স্ট্রিং থেকে কিছু অক্ষর মুছে ফেলা (বা না মোছা) কিন্তু বাকি অক্ষরের সিরিয়াল ঠিক রাখা।
 * 
 * Optimal Approach (2D DP / Tabulation):
 * `dp[i][j]` = `text1` এর প্রথম `i` টি অক্ষর এবং `text2` এর প্রথম `j` টি অক্ষরের মধ্যে LCS এর দৈর্ঘ্য।
 * ১. একটি (m+1) x (n+1) সাইজের 2D DP অ্যারে নেব, যার 0-তম রো এবং 0-তম কলাম 0 হবে (কারণ খালি স্ট্রিংয়ের সাথে ম্যাচ করলে LCS 0 হয়)।
 * ২. যদি `text1[i-1] == text2[j-1]` (অক্ষর মিলে যায়):
 *    - তাহলে আমরা উভয় স্ট্রিং থেকে ওই অক্ষরটি নেব। `dp[i][j] = 1 + dp[i-1][j-1]` (কোণাকুণি পেছনের মান + ১)।
 * ৩. যদি অক্ষর না মেলে:
 *    - তাহলে আমরা হয় `text1` এর একটি অক্ষর বাদ দেব, না হয় `text2` এর। এবং সর্বোচ্চটি নেব।
 *    - `dp[i][j] = max(dp[i-1][j], dp[i][j-1])` (উপরের বা বামের মান)।
 * 
 * Time Complexity: O(m * n) - যেখানে m এবং n হলো দুটি স্ট্রিংয়ের দৈর্ঘ্য।
 * Space Complexity: O(m * n) - 2D অ্যারে (চাইলে Space Optimized করে O(n) করা যায়)।
 */