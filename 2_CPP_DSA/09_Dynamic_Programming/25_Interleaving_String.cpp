#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int m = s1.length();
        int n = s2.length();
        
        if (m + n != s3.length()) return false;
        
        vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
        
        dp[0][0] = true; // ৩টি স্ট্রিংই খালি হলে
        
        // প্রথম কলাম (শুধু s1 দিয়ে s3 বানানো)
        for (int i = 1; i <= m; i++) {
            dp[i][0] = dp[i - 1][0] && s1[i - 1] == s3[i - 1];
        }
        
        // প্রথম রো (শুধু s2 দিয়ে s3 বানানো)
        for (int j = 1; j <= n; j++) {
            dp[0][j] = dp[0][j - 1] && s2[j - 1] == s3[j - 1];
        }
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                // s1 এর বর্তমান অক্ষর s3 এর সাথে মিললে
                bool matchS1 = (s1[i - 1] == s3[i + j - 1]) && dp[i - 1][j];
                
                // s2 এর বর্তমান অক্ষর s3 এর সাথে মিললে
                bool matchS2 = (s2[j - 1] == s3[i + j - 1]) && dp[i][j - 1];
                
                dp[i][j] = matchS1 || matchS2;
            }
        }
        
        return dp[m][n];
    }
};

int main() {
    string s1 = "aabcc";
    string s2 = "dbbca";
    string s3 = "aadbbcbcac";
    
    Solution sol;
    cout << "Is Interleave? " << (sol.isInterleave(s1, s2, s3) ? "Yes" : "No") << endl; 
    // Output: Yes
    
    return 0;
}























/*
 * Problem: 97. Interleaving String (LeetCode Medium) - **FAANG 2D DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `s1` এবং `s2` দেওয়া আছে। আমাদের চেক করতে হবে, এদেরকে জট পাকিয়ে (interleaving) `s3` তৈরি করা যায় কিনা।
 * Interleaving এর সময় `s1` এবং `s2` এর অক্ষরের সিরিয়াল (relative order) ঠিক থাকতে হবে।
 * 
 * Optimal Approach (2D DP):
 * `dp[i][j]` = `s1` এর প্রথম `i` টি অক্ষর এবং `s2` এর প্রথম `j` টি অক্ষর ব্যবহার করে 
 * `s3` এর প্রথম `i+j` টি অক্ষর তৈরি করা সম্ভব কিনা।
 * 
 * ১. যদি `s1[i-1] == s3[i+j-1]` হয়, তবে আমরা চেক করব `dp[i-1][j]` (অর্থাৎ `s1` এর আগের অক্ষরগুলো দিয়ে সম্ভব ছিল কিনা)।
 * ২. যদি `s2[j-1] == s3[i+j-1]` হয়, তবে আমরা চেক করব `dp[i][j-1]`।
 * ৩. যদি যেকোনো একটি শর্ত সত্যি হয় (||), তবে `dp[i][j] = true`।
 * 
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n) - (1D Array দিয়ে O(n) করা সম্ভব, তবে 2D বুঝতে সুবিধা হয়)।
 */