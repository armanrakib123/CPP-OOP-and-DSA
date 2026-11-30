#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        int m = obstacleGrid.size();
        int n = obstacleGrid[0].size();
        
        // যদি শুরুতেই বাধা থাকে
        if (obstacleGrid[0][0] == 1) return 0;
        
        vector<long long> dp(n, 0); // Overflow এড়াতে long long
        dp[0] = 1;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                // যদি বাধা থাকে
                if (obstacleGrid[i][j] == 1) {
                    dp[j] = 0;
                } 
                // যদি বাধা না থাকে (এবং প্রথম কলাম না হয়, প্রথম কলাম হলে উপরের মানই থাকবে)
                else if (j > 0) {
                    dp[j] += dp[j - 1]; // dp[j] (Top) + dp[j-1] (Left)
                }
            }
        }
        
        return dp[n - 1];
    }
};

int main() {
    vector<vector<int>> obstacleGrid = {
        {0, 0, 0},
        {0, 1, 0},
        {0, 0, 0}
    };
    
    Solution sol;
    cout << "Unique Paths with Obstacles: " << sol.uniquePathsWithObstacles(obstacleGrid) << endl; 
    // Output: 2
    
    return 0;
}
























/*
 * Problem: 63. Unique Paths II (LeetCode Medium) - **FAANG Grid DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি হুবহু Unique Paths এর মতই, তবে গ্রিডে কিছু বাধা (Obstacle) থাকতে পারে যা `1` দ্বারা চিহ্নিত।
 * কোনো সেলে `1` থাকলে সেই সেলের মধ্য দিয়ে যাওয়া যাবে না (পাথ সংখ্যা 0 হবে)।
 * 
 * Optimal Approach (Space Optimized 1D DP):
 * ১. একটি `dp` অ্যারে নেব যার সাইজ `n`। `dp[0] = 1` (শুরুর পয়েন্ট)।
 * ২. প্রতিটি সেলের জন্য চেক করব:
 *    - যদি বর্তমান সেলে বাধা (`obstacleGrid[i][j] == 1`) থাকে, তবে `dp[j] = 0` (এখানে পৌঁছানো সম্ভব নয়)।
 *    - যদি বাধা না থাকে, তবে `dp[j] += dp[j-1]` (উপরের মান + বামের মান)।
 * 
 * Time Complexity: O(m * n)
 * Space Complexity: O(n) - 1D Array.
 */