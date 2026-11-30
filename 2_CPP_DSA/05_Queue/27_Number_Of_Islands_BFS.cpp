#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
private:
    void bfs(vector<vector<char>>& grid, int r, int c) {
        int rows = grid.size();
        int cols = grid[0].size();
        
        queue<pair<int, int>> q;
        q.push({r, c});
        grid[r][c] = '0'; // ভিজিটেড হিসেবে '0' করে দেওয়া
        
        vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        
        while (!q.empty()) {
            auto curr = q.front();
            q.pop();
            
            for (auto dir : directions) {
                int nr = curr.first + dir.first;
                int nc = curr.second + dir.second;
                
                // বাউন্ডারি এবং '1' কিনা চেক করা
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == '1') {
                    grid[nr][nc] = '0'; // ভিজিটেড মার্ক করা
                    q.push({nr, nc});
                }
            }
        }
    }

public:
    int numIslands(vector<vector<char>>& grid) {
        if (grid.empty()) return 0;
        
        int rows = grid.size();
        int cols = grid[0].size();
        int islandCount = 0;
        
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == '1') {
                    islandCount++;
                    bfs(grid, i, j); // BFS চালিয়ে পুরো দ্বীপ মুছে ফেলা
                }
            }
        }
        
        return islandCount;
    }
};

int main() {
    Solution sol;
    vector<vector<char>> grid = {
        {'1','1','0','0','0'},
        {'1','1','0','0','0'},
        {'0','0','1','0','0'},
        {'0','0','0','1','1'}
    };
    cout << "Number of Islands: " << sol.numIslands(grid) << endl; // Output: 3
    return 0;
}






















/*
 * Problem: 200. Number of Islands (LeetCode Medium) - **BFS Version**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি 2D গ্রিড দেওয়া আছে যেখানে '1' হলো স্থলভাগ (land) এবং '0' হলো জলভাগ (water)। 
 * চারপাশ জলভাগ দ্বারা বেষ্টিত স্থলভাগকে একটি দ্বীপ (island) বলে। 
 * আমাদের মোট দ্বীপের সংখ্যা বের করতে হবে।
 * 
 * Optimal Approach (BFS):
 * ১. গ্রিডটি ট্রাভার্স করব।
 * ২. যখনই কোনো '1' পাব, আমাদের দ্বীপের কাউন্ট ১ বাড়াব।
 * ৩. এরপর ওই '1' থেকে BFS চালিয়ে তার চারপাশের সাথে যুক্ত সব '1' কে '0' (অথবা ভিজিটেড) করে দেব। 
 *    এর ফলে একটি দ্বীপের পুরো এলাকা একবারেই কভার হয়ে যাবে এবং পরে আর একই দ্বীপ কাউন্ট হবে না।
 * 
 * Time Complexity: O(R * C) - যেখানে R এবং C হলো গ্রিডের রো ও কলাম।
 * Space Complexity: O(min(R, C)) - BFS কিউয়ের সর্বোচ্চ সাইজ।
 */