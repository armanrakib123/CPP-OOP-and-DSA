#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int uniquePaths(int m, int n) {
        // প্রথম রো এর সবগুলোতে পৌঁছানোর উপায় ১টি
        vector<int> dp(n, 1);
        
        // 2য় রো থেকে লুপ শুরু
        for (int i = 1; i < m; i++) {
            // প্রথম কলামের মান সবসময় 1 থাকে, তাই j = 1 থেকে শুরু
            for (int j = 1; j < n; j++) {
                // dp[j] (নতুন) = dp[j] (পুরোনো/উপরের মান) + dp[j-1] (বামের মান)
                dp[j] += dp[j - 1];
            }
        }
        
        return dp[n - 1]; // গন্তব্যের পাথ সংখ্যা
    }
};

int main() {
    int m = 3, n = 7;
    
    Solution sol;
    cout << "Unique Paths (3x7): " << sol.uniquePaths(m, n) << endl; 
    // Output: 28
    
    return 0;
}























/*
 * Problem: 62. Unique Paths (LeetCode Medium) - **FAANG Grid DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি `m x n` গ্রিডের টপ-লেফট `(0, 0)` থেকে বটম-রাইট `(m-1, n-1)` এ পৌঁছাতে হবে।
 * আপনি শুধুমাত্র ডান দিকে (Right) অথবা নিচের দিকে (Down) মুভ করতে পারবেন। 
 * গন্তব্যে পৌঁছানোর মোট কতগুলো ইউনিক পাথ (Unique Paths) আছে?
 * 
 * Optimal Approach (Space Optimized 1D DP):
 * `dp[i][j]` = `(i, j)` সেলে পৌঁছানোর মোট পাথ = `dp[i-1][j]` (উপর থেকে আসা) + `dp[i][j-1]` (বাম থেকে আসা)।
 * 
 * যেহেতু বর্তমান রো এর মান বের করতে শুধুমাত্র আগের রো (উপরের মান) এবং বর্তমান রো এর আগের কলাম (বামের মান) লাগে, 
 * তাই 2D অ্যারের বদলে আমরা একটি মাত্র 1D `row` অ্যারে ব্যবহার করতে পারি।
 * 
 * ১. একটি 1D `dp` অ্যারে নেব যার সাইজ `n`, সবগুলোর মান 1 (কারণ প্রথম রো এর সবগুলো সেলে পৌঁছানোর উপায় মাত্র ১টি - শুধু ডানে যাওয়া)।
 * ২. এরপর 2য় রো থেকে শুরু করে লুপ চালাব। `dp[j] = dp[j] (উপরের মান) + dp[j-1] (বামের মান)`।
 * 
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 */