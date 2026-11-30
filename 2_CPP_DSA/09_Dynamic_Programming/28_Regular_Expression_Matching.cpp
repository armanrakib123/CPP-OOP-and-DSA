#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
public:
    bool isMatch(string s, string p) {
        int m = s.length();
        int n = p.length();
        
        vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
        dp[0][0] = true;
        
        // Base case: String empty, Pattern "a*b*c*" (0 occurrences)
        for (int j = 2; j <= n; j++) {
            if (p[j - 1] == '*') {
                dp[0][j] = dp[0][j - 2];
            }
        }
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                
                // ১. যদি ক্যারেক্টার মিলে যায় বা ডট থাকে
                if (p[j - 1] == '.' || p[j - 1] == s[i - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } 
                // ২. যদি স্টার থাকে
                else if (p[j - 1] == '*') {
                    // 0 occurrence (বাদ দেওয়া)
                    dp[i][j] = dp[i][j - 2];
                    
                    // 1 or more occurrences (যদি আগের অক্ষর স্ট্রিংয়ের সাথে মিলে বা ডট হয়)
                    if (p[j - 2] == '.' || p[j - 2] == s[i - 1]) {
                        dp[i][j] = dp[i][j] || dp[i - 1][j];
                    }
                }
            }
        }
        
        return dp[m][n];
    }
};

int main() {
    string s = "aab";
    string p = "c*a*b";
    
    Solution sol;
    cout << "Is Match? " << (sol.isMatch(s, p) ? "Yes" : "No") << endl; 
    // Output: Yes
    // 'c' occurs 0 times, 'a' occurs 2 times, 'b' occurs 1 time.
    
    return 0;
}






















/*
 * Problem: 10. Regular Expression Matching (LeetCode Hard) - **FAANG Core DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং `s` এবং একটি প্যাটার্ন `p` দেওয়া আছে। আমাদের চেক করতে হবে স্ট্রিংটি প্যাটার্নের সাথে পুরোপুরি ম্যাচ করে কিনা।
 * প্যাটার্নে ২টি বিশেষ ক্যারেক্টার আছে:
 * '.' (Dot): যেকোনো ১টি ক্যারেক্টারের সাথে ম্যাচ করে।
 * '*' (Star): এর ঠিক আগের ক্যারেক্টারটি ০ বার বা একাধিক বার রিপিট হতে পারে। (যেমন "a*" মানে "", "a", "aa", ইত্যাদি)।
 * 
 * Optimal Approach (2D DP Tabulation):
 * `dp[i][j]` = `s` এর প্রথম `i` ক্যারেক্টার এবং `p` এর প্রথম `j` ক্যারেক্টার ম্যাচ করে কিনা।
 * 
 * ১. Base Case: `dp[0][0] = true` (Empty string matches empty pattern)।
 * ২. 'a*' বা 'b*' টাইপ প্যাটার্নগুলো ০ বার ব্যবহার করে Empty string বানানো যায় কিনা তা চেক করতে হবে (`dp[0][j]`)।
 * ৩. লুপের ভেতরে:
 *    - যদি বর্তমান ক্যারেক্টারগুলো মিলে যায় (বা প্যাটার্নে '.' থাকে), তবে `dp[i][j] = dp[i-1][j-1]` (আগের রেজাল্টের ওপর নির্ভর করবে)।
 *    - যদি প্যাটার্নে '*' থাকে, তবে দুটি অপশন:
 *      ক) '*' এবং তার আগের অক্ষরটিকে পুরোপুরি বাদ দেওয়া (0 occurrences): `dp[i][j-2]`
 *      খ) যদি স্ট্রিংয়ের ক্যারেক্টারটি '*' এর আগের অক্ষরের সাথে মিলে (বা আগেরটি '.' হয়), তবে আমরা '*' কে একাধিকবার ব্যবহার করতে পারি: `dp[i-1][j]`
 * 
 * Time Complexity: O(S * P)
 * Space Complexity: O(S * P)
 */