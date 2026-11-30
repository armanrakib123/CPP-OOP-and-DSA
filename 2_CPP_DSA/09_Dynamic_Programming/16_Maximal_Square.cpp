#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maximalSquare(vector<vector<char>>& matrix) {
        if (matrix.empty()) return 0;
        
        int m = matrix.size();
        int n = matrix[0].size();
        
        vector<int> dp(n + 1, 0); // 1-indexed for simpler base cases
        int maxSide = 0;
        int prev = 0; // Top-Left value (dp[i-1][j-1])
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                int temp = dp[j]; // বর্তমান dp[j] হলো পরের লুপের জন্য Top-Left (prev)
                
                if (matrix[i - 1][j - 1] == '1') {
                    // dp[j] (new) = min(Top, Left, Top-Left) + 1
                    dp[j] = min({dp[j], dp[j - 1], prev}) + 1;
                    maxSide = max(maxSide, dp[j]);
                } else {
                    dp[j] = 0; // '0' পেলে ওই কর্নারে কোনো স্কোয়ার হতে পারবে না
                }
                
                prev = temp; // পরের কলামের জন্য Top-Left আপডেট
            }
        }
        
        return maxSide * maxSide; // Area = side * side
    }
};

int main() {
    vector<vector<char>> matrix = {
        {'1', '0', '1', '0', '0'},
        {'1', '0', '1', '1', '1'},
        {'1', '1', '1', '1', '1'},
        {'1', '0', '0', '1', '0'}
    };
    
    Solution sol;
    cout << "Maximal Square Area: " << sol.maximalSquare(matrix) << endl; 
    // Output: 4 (একটি 2x2 স্কোয়ার আছে)
    
    return 0;
}




















/*
 * Problem: 221. Maximal Square (LeetCode Medium) - **FAANG DP Masterpiece**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি 2D গ্রিড দেওয়া আছে ('0' এবং '1')।
 * আমাদের এমন একটি বর্গক্ষেত্র (Square) খুঁজে বের করতে হবে যা সম্পূর্ণ '1' দ্বারা গঠিত এবং তার ক্ষেত্রফল (Area) সর্বোচ্চ।
 * 
 * Optimal Approach (Space Optimized 1D DP):
 * `dp[i][j]` = `(i, j)` সেলটিকে বটম-রাইট কর্নার (bottom-right corner) ধরে তৈরি করা যায় এমন সর্বোচ্চ বর্গের বাহুর দৈর্ঘ্য।
 * 
 * যদি `matrix[i][j] == '1'` হয়, তবে এটি একটি বর্গের কর্নার হতে পারবে যদি এর উপরের, বামের এবং কোণাকুণি উপরের (top-left) সেলগুলোও '1' হয়।
 * সূত্র: `dp[i][j] = min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1]) + 1`
 * 
 * Space Optimization:
 * যেহেতু আমাদের শুধু উপরের রো (`dp[i-1]`) এবং বর্তমান রো এর আগের মান (`dp[j-1]`) লাগে, 
 * আমরা 1D অ্যারে ব্যবহার করতে পারি। কোণাকুণি পেছনের মানটি একটি `prev` ভ্যারিয়েবলে স্টোর করে রাখব।
 * 
 * Time Complexity: O(m * n)
 * Space Complexity: O(n) - 1D DP Array.
 */