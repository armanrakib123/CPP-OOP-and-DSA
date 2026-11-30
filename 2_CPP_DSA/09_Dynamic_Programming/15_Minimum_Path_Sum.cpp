#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                // (0,0) এর জন্য কিছু করার নেই
                if (i == 0 && j == 0) continue;
                
                // শুধু বাম থেকে আসা সম্ভব (প্রথম রো)
                if (i == 0) {
                    grid[i][j] += grid[i][j - 1];
                }
                // শুধু উপর থেকে আসা সম্ভব (প্রথম কলাম)
                else if (j == 0) {
                    grid[i][j] += grid[i - 1][j];
                }
                // উপর এবং বাম থেকে আসা সম্ভব (বাকি সব সেল)
                else {
                    grid[i][j] += min(grid[i - 1][j], grid[i][j - 1]);
                }
            }
        }
        
        return grid[m - 1][n - 1]; // গন্তব্যের সর্বনিম্ন খরচ
    }
};

int main() {
    vector<vector<int>> grid = {
        {1, 3, 1},
        {1, 5, 1},
        {4, 2, 1}
    };
    
    Solution sol;
    cout << "Minimum Path Sum: " << sol.minPathSum(grid) << endl; 
    // Output: 7 (Path: 1 -> 3 -> 1 -> 1 -> 1)
    
    return 0;
}























/*
 * Problem: 64. Minimum Path Sum (LeetCode Medium) - **FAANG Grid DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি `m x n` গ্রিড দেওয়া আছে, যার প্রতিটি সেলে একটি পজিটিভ সংখ্যা আছে।
 * টপ-লেফট থেকে বটম-রাইট এ যাওয়ার এমন একটি পাথ বের করতে হবে যার যোগফল (Sum) সর্বনিম্ন হয়।
 * আপনি শুধুমাত্র ডান দিকে (Right) অথবা নিচের দিকে (Down) মুভ করতে পারবেন।
 * 
 * Optimal Approach (In-place DP):
 * এটি 1D অ্যারে দিয়েও করা যায়। কিন্তু গ্রিডটি মডিফাই করার অনুমতি থাকলে, আমরা `grid` কেই সরাসরি 
 * DP টেবিল হিসেবে ব্যবহার করে Space Complexity O(1) করতে পারি।
 * 
 * `grid[i][j]` এ পৌঁছানোর ন্যূনতম খরচ = `grid[i][j]` (বর্তমান সেলের খরচ) + `min(উপরের খরচ, বামের খরচ)`।
 * ১. প্রথম রো এবং প্রথম কলামের ক্ষেত্রে শুধু এক দিক থেকেই (বাম থেকে বা উপর থেকে) আসা সম্ভব। 
 * ২. বাকি সেলগুলোতে উপর এবং বামের মধ্যে যেটি ছোট, সেটির সাথে বর্তমান সেলের মান যোগ করব।
 * 
 * Time Complexity: O(m * n)
 * Space Complexity: O(1) - In-place modification.
 */