#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        
        // যদি শুরু বা শেষ পয়েন্ট ব্লকড থাকে
        if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) return -1;
        if (n == 1) return 1; // 1x1 grid special case
        
        queue<pair<int, int>> q;
        q.push({0, 0});
        grid[0][0] = 1; // Visited + Distance tracking
        
        // আট দিকের কোঅর্ডিনেট
        vector<pair<int, int>> dirs = {
            {-1, -1}, {-1, 0}, {-1, 1},
            { 0, -1},          { 0, 1},
            { 1, -1}, { 1, 0}, { 1, 1}
        };
        
        while (!q.empty()) {
            auto curr = q.front();
            q.pop();
            
            int r = curr.first;
            int c = curr.second;
            int dist = grid[r][c];
            
            if (r == n - 1 && c == n - 1) return dist;
            
            // ৮ দিকে মুভ করা
            for (auto dir : dirs) {
                int nr = r + dir.first;
                int nc = c + dir.second;
                
                // যদি ভ্যালিড সেল হয় এবং খালি থাকে
                if (nr >= 0 && nc >= 0 && nr < n && nc < n && grid[nr][nc] == 0) {
                    grid[nr][nc] = dist + 1; // দূরত্ব আপডেট (Visited mark হিসেবেও কাজ করবে)
                    q.push({nr, nc});
                }
            }
        }
        
        return -1; // পৌঁছানো সম্ভব না হলে
    }
};

int main() {
    vector<vector<int>> grid = {
        {0, 0, 0},
        {1, 1, 0},
        {1, 1, 0}
    };
    
    Solution sol;
    cout << "Shortest Path Length: " << sol.shortestPathBinaryMatrix(grid) << endl; 
    // Output: 4 
    // (0,0) -> (0,1) -> (0,2) -> (1,2) -> (2,2)
    
    return 0;
}




















/*
 * Problem: 1091. Shortest Path in Binary Matrix (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি N x N বাইনারি গ্রিড দেওয়া আছে। 0 মানে খালি এবং 1 মানে বাধা।
 * আমাদের টপ-লেফট `(0, 0)` থেকে বটম-রাইট `(N-1, N-1)` এ পৌঁছানোর শর্টেস্ট পাথ বের করতে হবে।
 * আমরা আট (8) দিকে মুভ করতে পারি।
 * 
 * Optimal Approach (BFS):
 * যখনই কোনো আনওয়েটেড গ্রাফে (unweighted graph) শর্টেস্ট পাথের কথা বলা হবে, সবসময় BFS ব্যবহার করতে হবে।
 * ১. প্রথমে চেক করব `(0, 0)` বা `(N-1, N-1)` এর মান 1 কিনা। যদি 1 হয়, তবে পাথ নেই (-1)।
 * ২. Queue তে `{0, 0}` পুশ করব এবং গ্রিডেই এটিকে 1 করে দেব (visited mark)।
 * ৩. BFS চালানোর সময় ৮টি দিকে চেক করব। যদি 0 পাই, তবে সেখানে যাব এবং গ্রিডে তার মান `আগের মান + 1` করে দেব (এভাবে দূরত্ব হিসাব হবে)।
 * ৪. যখন `(N-1, N-1)` এ পৌঁছাব, তখন ওই সেলের মান রিটার্ন করব।
 * 
 * Time Complexity: O(N^2)
 * Space Complexity: O(N^2) - Queue এর জন্য।
 */