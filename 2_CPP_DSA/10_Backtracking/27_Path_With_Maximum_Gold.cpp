#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
private:
    int dfs(vector<vector<int>>& grid, int r, int c) {
        if (r < 0 || c < 0 || r >= grid.size() || c >= grid[0].size() || grid[r][c] == 0) {
            return 0;
        }
        
        int currentGold = grid[r][c];
        
        // ভিজিটেড মার্ক করা
        grid[r][c] = 0;
        
        // চারদিকে এক্সপ্লোর করা
        int maxGold = 0;
        maxGold = max(maxGold, dfs(grid, r - 1, c)); // Up
        maxGold = max(maxGold, dfs(grid, r + 1, c)); // Down
        maxGold = max(maxGold, dfs(grid, r, c - 1)); // Left
        maxGold = max(maxGold, dfs(grid, r, c + 1)); // Right
        
        // Backtrack: আসল সোনা ফেরত আনা
        grid[r][c] = currentGold;
        
        return currentGold + maxGold;
    }

public:
    int getMaximumGold(vector<vector<int>>& grid) {
        int maxTotal = 0;
        
        for (int i = 0; i < grid.size(); i++) {
            for (int j = 0; j < grid[0].size(); j++) {
                if (grid[i][j] != 0) {
                    maxTotal = max(maxTotal, dfs(grid, i, j));
                }
            }
        }
        
        return maxTotal;
    }
};

int main() {
    vector<vector<int>> grid = {
        {0, 6, 0},
        {5, 8, 7},
        {0, 9, 0}
    };
    
    Solution sol;
    cout << "Maximum Gold: " << sol.getMaximumGold(grid) << endl; 
    // Output: 24 (Path: 9 -> 8 -> 7)
    
    return 0;
}























/*
 * Problem: 1219. Path with Maximum Gold (LeetCode Medium) - **FAANG Matrix Backtracking**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি 2D গ্রিড দেওয়া আছে, যেখানে কিছু ঘরে সোনা (Gold) আছে এবং কিছু ঘর ফাঁকা (0)।
 * আপনি যেকোনো সোনার ঘর থেকে যাত্রা শুরু করতে পারেন। চারদিকে (Up, Down, Left, Right) যেতে পারবেন, 
 * কিন্তু ফাঁকা ঘরে (0) যেতে পারবেন না এবং একই ঘরে দুবার যেতে পারবেন না।
 * সর্বোচ্চ কত সোনা সংগ্রহ করা সম্ভব?
 * 
 * Optimal Approach (DFS + Backtracking):
 * ১. গ্রিডের প্রতিটি সেলে লুপ চালাব। যেখানে 0 নয় (সোনা আছে), সেখান থেকে DFS শুরু করব।
 * ২. `dfs(r, c)` ফাংশনে বর্তমান সেলের সোনা নিয়ে সেলটিকে 0 বানিয়ে দেব (যাতে আবার ভিজিট না করি)।
 * ৩. চারদিকে রিকার্সিভলি `dfs()` কল করে সর্বোচ্চ সোনা বের করব।
 * ৪. ব্যাকট্র্যাক করার সময় সেলটিকে আবার তার আসল মান ফিরিয়ে দেব (যাতে অন্য কোনো পাথ একে ব্যবহার করতে পারে)।
 * 
 * Time Complexity: O(M * N * 4^K) - K হলো সোনার ঘরের সংখ্যা। (Pruning এর কারণে অনেক ফাস্ট)।
 * Space Complexity: O(K) - রিকার্সন স্ট্যাক।
 */