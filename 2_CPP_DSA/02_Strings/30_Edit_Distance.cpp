#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = word1.length();
        int n = word2.length();
        
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Base cases
        for (int i = 0; i <= m; i++) dp[i][0] = i; // word2 ফাঁকা হলে Delete করতে হবে
        for (int j = 0; j <= n; j++) dp[0][j] = j; // word1 ফাঁকা হলে Insert করতে হবে
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1]; // ক্যারেক্টার মিলে গেলে কোনো অপারেশন লাগবে না
                } else {
                    dp[i][j] = min({
                        dp[i - 1][j - 1] + 1, // Replace
                        dp[i - 1][j] + 1,     // Delete
                        dp[i][j - 1] + 1      // Insert
                    });
                }
            }
        }
        
        return dp[m][n];
    }
};

int main() {
    Solution sol;
    cout << "Edit Distance ('horse', 'ros'): " << sol.minDistance("horse", "ros") << endl; // Output: 3
    return 0;
}





























/*
 * Problem: 72. Edit Distance (LeetCode Medium/Hard)
 * 
 * Approach & Intuition:
 * দুটি স্ট্রিং word1 এবং word2 দেওয়া আছে। word1 কে word2 তে পরিবর্তন করতে সর্বনিম্ন কতগুলো অপারেশন (Insert, Delete, Replace) লাগবে তা বের করতে হবে।
 * 
 * Optimal Approach (Dynamic Programming - Bottom Up):
 * dp[i][j] নির্দেশ করে word1 এর প্রথম i ক্যারেক্টারকে word2 এর প্রথম j ক্যারেক্টারে পরিবর্তন করতে কতগুলো অপারেশন লাগবে।
 * যদি word1[i-1] == word2[j-1] হয়, তবে কোনো অপারেশন লাগবে না (dp[i][j] = dp[i-1][j-1])।
 * না মিললে আমরা ৩টি কাজ করতে পারি:
 * ১. Insert: dp[i][j-1] + 1
 * ২. Delete: dp[i-1][j] + 1
 * ৩. Replace: dp[i-1][j-1] + 1
 * আমরা এই ৩টির মধ্যে মিনিমাম মান নেব।
 * 
 * Time Complexity: O(M * N)
 * Space Complexity: O(M * N)
 */