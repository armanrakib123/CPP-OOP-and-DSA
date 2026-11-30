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
        
        // Base case: Pattern with '*' matching empty string
        for (int j = 1; j <= n; j++) {
            if (p[j - 1] == '*') {
                dp[0][j] = dp[0][j - 1];
            }
        }
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                
                // ১. যদি ক্যারেক্টার মিলে বা '?' থাকে
                if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
                // ২. যদি '*' থাকে
                else if (p[j - 1] == '*') {
                    // dp[i][j-1] (Empty string match) OR dp[i-1][j] (Match current char)
                    dp[i][j] = dp[i][j - 1] || dp[i - 1][j];
                }
            }
        }
        
        return dp[m][n];
    }
};

int main() {
    string s = "adceb";
    string p = "*a*b";
    
    Solution sol;
    cout << "Is Wildcard Match? " << (sol.isMatch(s, p) ? "Yes" : "No") << endl; 
    // Output: Yes
    // First '*' matches "", 'a' matches 'a', second '*' matches "dce", 'b' matches 'b'.
    
    return 0;
}

























/*
 * Problem: 44. Wildcard Matching (LeetCode Hard) - **FAANG Advanced String DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি Regular Expression Matching এর কাছাকাছি একটি সমস্যা।
 * '?' (Question Mark): যেকোনো ১টি ক্যারেক্টারের সাথে ম্যাচ করে। (যেমন '.' ইন রেগুলার এক্সপ্রেশন)
 * '*' (Star): যেকোনো সিকোয়েন্সের ক্যারেক্টারের সাথে ম্যাচ করে (এমনকি খালি স্ট্রিং বা "").
 * (এখানে '*' এর আগের অক্ষরের ওপর কোনো নির্ভরতা নেই, সে নিজেই যেকোনো কিছু হতে পারে)।
 * 
 * Optimal Approach (2D DP Tabulation):
 * `dp[i][j]` = `s` এর প্রথম `i` এবং `p` এর প্রথম `j` ক্যারেক্টার ম্যাচ করে কিনা।
 * 
 * ১. Base Case: `dp[0][0] = true`।
 * ২. Pattern এ যদি শুধুই '*' থাকে, তবে তা Empty string এর সাথে ম্যাচ করবে।
 * ৩. লুপের ভেতরে:
 *    - যদি ক্যারেক্টার মিলে বা '?' থাকে, `dp[i][j] = dp[i-1][j-1]`।
 *    - যদি '*' থাকে, তবে দুটি অপশন:
 *      ক) '*' কে Empty string (0 ক্যারেক্টার) হিসেবে ধরা: `dp[i][j-1]`
 *      খ) '*' কে বর্তমান ক্যারেক্টারটির সাথে ম্যাচ করানো (এবং আরও ক্যারেক্টার নিতে পারবে): `dp[i-1][j]`
 * 
 * Time Complexity: O(S * P)
 * Space Complexity: O(S * P) - (1D অ্যারে দিয়ে O(P) করা যায়)
 */