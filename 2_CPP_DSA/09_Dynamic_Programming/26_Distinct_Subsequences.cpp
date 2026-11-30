#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
public:
    int numDistinct(string s, string t) {
        int m = s.length();
        int n = t.length();
        
        // Overflow এড়াতে unsigned int বা double (বা long long)
        vector<unsigned int> dp(n + 1, 0);
        dp[0] = 1; // t যদি empty হয়, তবে উপায় ১টি
        
        for (int i = 1; i <= m; i++) {
            // পেছনের দিক থেকে আপডেট করতে হবে, যাতে dp[j-1] (কোণাকুণি আগের মান) ওভাররাইট না হয়
            for (int j = n; j >= 1; j--) {
                if (s[i - 1] == t[j - 1]) {
                    dp[j] += dp[j - 1];
                }
            }
        }
        
        return dp[n];
    }
};

int main() {
    string s = "rabbbit";
    string t = "rabbit";
    
    Solution sol;
    cout << "Distinct Subsequences: " << sol.numDistinct(s, t) << endl; 
    // Output: 3 (We can remove any of the 3 'b's to form "rabbit")
    
    return 0;
}























/*
 * Problem: 115. Distinct Subsequences (LeetCode Hard) - **FAANG Classic Subsequence DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `s` এবং `t` দেওয়া আছে। `s` এর কতগুলো আলাদা (Distinct) সাবসিকোয়েন্স (subsequence) `t` এর সমান তা বের করতে হবে।
 * 
 * Optimal Approach (Space Optimized 1D DP):
 * `dp[i][j]` = `s` এর প্রথম `i` টি অক্ষর ব্যবহার করে `t` এর প্রথম `j` টি অক্ষর বানানোর মোট উপায়।
 * 
 * ১. Base case: `t` যদি খালি (empty) হয়, তবে `s` থেকে তা বানানোর উপায় 1 (সব মুছে ফেলা)। 
 *    `dp[i][0] = 1`।
 * ২. যদি অক্ষর মিলে যায় (`s[i-1] == t[j-1]`):
 *    - আমরা `s` এর ওই অক্ষরটি ব্যবহার করতে পারি: `dp[i-1][j-1]`
 *    - অথবা আমরা সেটি ব্যবহার না করেও `t` বানাতে পারি (অন্য কোনো আগের অক্ষর দিয়ে): `dp[i-1][j]`
 *    - মোট উপায় = `dp[i-1][j-1] + dp[i-1][j]`
 * ৩. যদি না মেলে:
 *    - আমরা ওই অক্ষরটি ব্যবহার করতে পারব না। উপায় = `dp[i-1][j]`।
 * 
 * Space Optimization:
 * যেহেতু `dp[i][j]` শুধুমাত্র `dp[i-1]` (আগের রো) এর ওপর নির্ভর করে, তাই আমরা 1D অ্যারে দিয়ে পিছন থেকে (reverse) আপডেট করতে পারি।
 * 
 * Time Complexity: O(m * n)
 * Space Complexity: O(n) - (n হলো t এর দৈর্ঘ্য)।
 */