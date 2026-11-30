#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;


class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = word1.length();
        int n = word2.length();
        
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Base Cases Initialization
        for (int i = 0; i <= m; i++) dp[i][0] = i; // Deletions
        for (int j = 0; j <= n; j++) dp[0][j] = j; // Insertions
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                // যদি অক্ষর মিলে যায়
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1]; // No operation
                } 
                // না মিললে
                else {
                    dp[i][j] = 1 + min({
                        dp[i - 1][j],    // Delete
                        dp[i][j - 1],    // Insert
                        dp[i - 1][j - 1] // Replace
                    });
                }
            }
        }
        
        return dp[m][n];
    }
};

int main() {
    string word1 = "horse";
    string word2 = "ros";
    
    Solution sol;
    cout << "Minimum Edit Distance: " << sol.minDistance(word1, word2) << endl; 
    // Output: 3 
    // horse -> rorse (replace h with r)
    // rorse -> rose (remove r)
    // rose -> ros (remove e)
    
    return 0;
}



























/*
 * Problem: 72. Edit Distance (LeetCode Hard) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `word1` এবং `word2` দেওয়া আছে। `word1` কে পরিবর্তন করে `word2` বানাতে সর্বনিম্ন কয়টি অপারেশন লাগবে?
 * অনুমোদিত অপারেশনসমূহ: Insert (যুক্ত করা), Delete (মুছে ফেলা), Replace (পরিবর্তন করা)।
 * 
 * Optimal Approach (2D DP / Tabulation):
 * এটি LCS (Longest Common Subsequence) এর একটি এক্সটেনশন।
 * `dp[i][j]` = `word1` এর প্রথম `i` টি অক্ষরকে `word2` এর প্রথম `j` টি অক্ষরে রূপান্তর করার ন্যূনতম খরচ।
 * 
 * ১. Base Cases:
 *    - `word1` খালি হলে, `word2` বানাতে j টি Insert লাগবে (dp[0][j] = j)।
 *    - `word2` খালি হলে, `word1` থেকে i টি Delete করতে হবে (dp[i][0] = i)।
 * ২. যদি অক্ষর মিলে যায় (`word1[i-1] == word2[j-1]`):
 *    - কোনো অপারেশন লাগবে না, তাই খরচ `dp[i-1][j-1]`।
 * ৩. যদি অক্ষর না মেলে, তবে ৩টি অপশনের মধ্যে ন্যূনতমটি নিয়ে +1 যোগ করব:
 *    - Insert: `dp[i][j-1]` (word2 এর একটি ক্যারেক্টার অ্যাড করা)
 *    - Delete: `dp[i-1][j]` (word1 এর একটি ক্যারেক্টার ডিলিট করা)
 *    - Replace: `dp[i-1][j-1]` (word1 এর ক্যারেক্টার পরিবর্তন করা)
 * 
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 */