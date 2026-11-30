#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
private:
    void dfs(vector<vector<int>>& grid, int r, int c) {
        int n = grid.size();
        if (r < 0 || c < 0 || r >= n || c >= n || grid[r][c] == 1) {
            return;
        }
        
        // ভিজিটেড মার্ক করা (1 বানিয়ে দেওয়া)
        grid[r][c] = 1;
        
        dfs(grid, r + 1, c);
        dfs(grid, r - 1, c);
        dfs(grid, r, c + 1);
        dfs(grid, r, c - 1);
    }

public:
    int regionsBySlashes(vector<string>& grid) {
        int n = grid.size();
        vector<vector<int>> expandedGrid(n * 3, vector<int>(n * 3, 0));
        
        // ১. গ্রিডটিকে ৩ গুণ বড় (Upscale) করা
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int r = i * 3;
                int c = j * 3;
                
                if (grid[i][j] == '\\') { // C++ এ Backslash এস্কেপ করতে \\ লাগে
                    expandedGrid[r][c] = 1;
                    expandedGrid[r+1][c+1] = 1;
                    expandedGrid[r+2][c+2] = 1;
                } else if (grid[i][j] == '/') {
                    expandedGrid[r][c+2] = 1;
                    expandedGrid[r+1][c+1] = 1;
                    expandedGrid[r+2][c] = 1;
                }
            }
        }
        
        // ২. DFS দিয়ে অঞ্চলগুলো গুনে বের করা
        int regions = 0;
        for (int i = 0; i < n * 3; i++) {
            for (int j = 0; j < n * 3; j++) {
                if (expandedGrid[i][j] == 0) {
                    regions++;
                    dfs(expandedGrid, i, j);
                }
            }
        }
        
        return regions;
    }
};

int main() {
    vector<string> grid = {
        " /",
        "/ "
    };
    
    Solution sol;
    cout << "Regions: " << sol.regionsBySlashes(grid) << endl; 
    // Output: 2
    
    return 0;
}






















/*
 * Problem: 959. Regions Cut By Slashes (LeetCode Medium) - **FAANG Disjoint Set/Graph**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি N x N গ্রিড দেওয়া আছে, যার সেলগুলোতে '/', '\', বা ' ' (খালি) থাকতে পারে।
 * এই স্ল্যাশগুলো (slashes) গ্রিডকে কয়েকটি অঞ্চলে (regions) ভাগ করে। আমাদের মোট কতগুলো অঞ্চল তৈরি হয়েছে তা বের করতে হবে।
 * 
 * Optimal Approach (Grid Upscaling + DFS/BFS):
 * স্ল্যাশ নিয়ে কাজ করা কঠিন, কারণ এরা একটি সেলের ডায়াগোনাল। 
 * তাই আমরা গ্রিডটিকে জুম (Upscale) করব। প্রতিটি ১x১ সেলকে একটি ৩x৩ ম্যাট্রিক্সে রূপান্তর করব।
 * - যদি '\' থাকে:
 *   1 0 0
 *   0 1 0
 *   0 0 1
 * - যদি '/' থাকে:
 *   0 0 1
 *   0 1 0
 *   1 0 0
 * - যদি ' ' থাকে:
 *   0 0 0
 *   0 0 0
 *   0 0 0
 * 
 * এবার এই নতুন 3N x 3N ম্যাট্রিক্সে 1 গুলো দেয়াল হিসেবে কাজ করবে। 
 * আমাদের কাজ শুধু 0 গুলোর (ফাঁকা জায়গা) উপর "Number of Islands" (DFS) চালিয়ে মোট অঞ্চল গুনে ফেলা।
 * 
 * Time Complexity: O((3N) * (3N)) = O(N^2)
 * Space Complexity: O(N^2)
 */