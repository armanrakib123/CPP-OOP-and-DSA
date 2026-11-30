#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isMatch(string s, string p) {
        int m = s.length(), n = p.length();
        vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
        
        dp[0][0] = true; // ফাঁকা স্ট্রিং এবং ফাঁকা প্যাটার্ন
        
        // ফাঁকা স্ট্রিংয়ের সাথে প্যাটার্ন মেলানো (যেমন "a*b*")
        for (int j = 2; j <= n; j++) {
            if (p[j - 1] == '*') {
                dp[0][j] = dp[0][j - 2];
            }
        }
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s[i - 1] == p[j - 1] || p[j - 1] == '.') {
                    // ক্যারেক্টার মিললে বা '.' হলে
                    dp[i][j] = dp[i - 1][j - 1];
                } else if (p[j - 1] == '*') {
                    // '*' পেলে দুটি অপশন:
                    // ১. আগের ক্যারেক্টারটি ০ বার নিব (dp[i][j-2])
                    // ২. আগের ক্যারেক্টারটি একবার বা একাধিকবার নিব (যদি ম্যাচ করে)
                    dp[i][j] = dp[i][j - 2];
                    if (p[j - 2] == '.' || p[j - 2] == s[i - 1]) {
                        dp[i][j] = dp[i][j] | dp[i - 1][j];
                    }
                }
            }
        }
        
        return dp[m][n];
    }
};

int main() {
    Solution sol;
    cout << "Match ('aa', 'a*'): " << (sol.isMatch("aa", "a*") ? "True" : "False") << endl; // Output: True
    return 0;
}

























/*
 * Problem: 10. Regular Expression Matching (LeetCode Hard)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিং s এবং একটি প্যাটার্ন p দেওয়া আছে। প্যাটার্নে '.' এবং '*' থাকতে পারে।
 * '.' যেকোনো একটি ক্যারেক্টারকে নির্দেশ করে।
 * '*' তার ঠিক আগের ক্যারেক্টারটিকে ০ বার বা একাধিকবার পুনরাবৃত্তি করতে পারে।
 * 
 * Optimal Approach (Dynamic Programming - Bottom Up):
 * আমরা একটি 2D DP টেবিল ব্যবহার করব যেখানে dp[i][j] নির্দেশ করবে s এর প্রথম i ক্যারেক্টার এবং p এর প্রথম j ক্যারেক্টার মিলে কি না।
 * 
 * Time Complexity: O(M * N) - M এবং N হলো s এবং p এর দৈর্ঘ্য।
 * Space Complexity: O(M * N) - DP টেবিলের জন্য।
 */