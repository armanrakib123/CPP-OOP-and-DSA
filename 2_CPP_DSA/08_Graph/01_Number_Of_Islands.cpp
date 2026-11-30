#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void dfs(vector<vector<char>>& grid, int r, int c) {
        int rows = grid.size();
        int cols = grid[0].size();
        
        // Base case: বাউন্ডারির বাইরে বা পানি হলে থেমো যাও
        if (r < 0 || c < 0 || r >= rows || c >= cols || grid[r][c] == '0') {
            return;
        }
        
        // বর্তমান মাটিকে পানি বানিয়ে দাও (Visited mark)
        grid[r][c] = '0';
        
        // চারদিকে DFS কল করা
        dfs(grid, r + 1, c); // Down
        dfs(grid, r - 1, c); // Up
        dfs(grid, r, c + 1); // Right
        dfs(grid, r, c - 1); // Left
    }

public:
    int numIslands(vector<vector<char>>& grid) {
        if (grid.empty()) return 0;
        
        int islandsCount = 0;
        
        for (int i = 0; i < grid.size(); i++) {
            for (int j = 0; j < grid[0].size(); j++) {
                // যদি মাটি পাই, তাহলে একটি দ্বীপ শুরু হলো
                if (grid[i][j] == '1') {
                    islandsCount++;
                    // DFS দিয়ে পুরো দ্বীপ ডুবিয়ে দাও
                    dfs(grid, i, j);
                }
            }
        }
        
        return islandsCount;
    }
};

int main() {
    vector<vector<char>> grid = {
        {'1', '1', '0', '0', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '1', '0', '0'},
        {'0', '0', '0', '1', '1'}
    };
    
    Solution sol;
    cout << "Number of Islands: " << sol.numIslands(grid) << endl; 
    // Output: 3
    return 0;
}























/*
 * Problem: 200. Number of Islands (LeetCode Medium) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ২ডি গ্রিড দেওয়া আছে যেখানে '1' হলো মাটি (Land) এবং '0' হলো পানি (Water)।
 * পাশাপাশি বা উপর-নিচে যুক্ত '1' গুলো মিলে একটি দ্বীপ (Island) তৈরি করে। আমাদের মোট দ্বীপের সংখ্যা গুনতে হবে।
 * 
 * Optimal Approach (DFS / Graph Traversal):
 * এটি একটি Connected Components গণনার সমস্যা।
 * ১. পুরো গ্রিডে লুপ চালাব। যখনই আমরা একটি '1' (মাটি) পাব, তখন আমরা একটি নতুন দ্বীপ পেয়েছি। `islandsCount` বাড়াব।
 * ২. এরপর সেই '1' থেকে শুরু করে Depth-First Search (DFS) চালাব। 
 * ৩. DFS এর কাজ হলো এই মাটির সাথে যুক্ত সকল '1' খুঁজে বের করা এবং সেগুলোকে '0' (পানি) বা ভিজিটেড করে দেওয়া,
 *    যাতে ভবিষ্যতে আমরা একই দ্বীপ আবার না গুনি।
 * ৪. DFS ডানে, বামে, উপরে এবং নিচে যাবে।
 * 
 * Time Complexity: O(R * C) - যেখানে R হলো রো সংখ্যা এবং C হলো কলাম সংখ্যা। প্রতিটি সেল সর্বোচ্চ একবার ভিজিট হবে।
 * Space Complexity: O(R * C) - রিকার্সন স্ট্যাকের জন্য (Worst Case: যখন পুরো গ্রিডই মাটি)।
 */