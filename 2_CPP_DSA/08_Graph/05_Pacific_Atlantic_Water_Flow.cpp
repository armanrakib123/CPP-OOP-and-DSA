#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void dfs(vector<vector<int>>& heights, vector<vector<bool>>& visited, int r, int c) {
        visited[r][c] = true;
        int rows = heights.size();
        int cols = heights[0].size();
        
        vector<pair<int, int>> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        
        for (auto dir : dirs) {
            int nr = r + dir.first;
            int nc = c + dir.second;
            
            // যদি বাউন্ডারির ভেতরে থাকে, ভিজিট না করা হয়ে থাকে, এবং উচ্চতা বেশি বা সমান হয়
            if (nr >= 0 && nc >= 0 && nr < rows && nc < cols && 
                !visited[nr][nc] && heights[nr][nc] >= heights[r][c]) {
                dfs(heights, visited, nr, nc);
            }
        }
    }

public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        if (heights.empty()) return {};
        
        int rows = heights.size();
        int cols = heights[0].size();
        
        vector<vector<bool>> pac(rows, vector<bool>(cols, false));
        vector<vector<bool>> atl(rows, vector<bool>(cols, false));
        
        // বাম কলাম (Pac) এবং ডান কলাম (Atl) থেকে DFS
        for (int i = 0; i < rows; i++) {
            dfs(heights, pac, i, 0); // Pacific (Left)
            dfs(heights, atl, i, cols - 1); // Atlantic (Right)
        }
        
        // উপরের রো (Pac) এবং নিচের রো (Atl) থেকে DFS
        for (int j = 0; j < cols; j++) {
            dfs(heights, pac, 0, j); // Pacific (Top)
            dfs(heights, atl, rows - 1, j); // Atlantic (Bottom)
        }
        
        vector<vector<int>> result;
        // যে সেলগুলো উভয় সমুদ্র থেকে অ্যাক্সেসযোগ্য
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (pac[i][j] && atl[i][j]) {
                    result.push_back({i, j});
                }
            }
        }
        
        return result;
    }
};

int main() {
    vector<vector<int>> heights = {
        {1, 2, 2, 3, 5},
        {3, 2, 3, 4, 4},
        {2, 4, 5, 3, 1},
        {6, 7, 1, 4, 5},
        {5, 1, 1, 2, 4}
    };
    
    Solution sol;
    vector<vector<int>> result = sol.pacificAtlantic(heights);
    
    cout << "Cells that flow to both oceans:\n";
    for (auto cell : result) {
        cout << "[" << cell[0] << ", " << cell[1] << "] ";
    }
    cout << endl;
    // Output: [0, 4] [1, 3] [1, 4] [2, 2] [3, 0] [3, 1] [4, 0] 
    
    return 0;
}



















/*
 * Problem: 417. Pacific Atlantic Water Flow (LeetCode Medium) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি দ্বীপে পাহাড়ের উচ্চতা গ্রিড আকারে দেওয়া আছে। 
 * দ্বীপের বাম ও ওপরের অংশ হলো প্যাসিফিক মহাসাগর (Pacific Ocean) এবং ডান ও নিচের অংশ আটলান্টিক মহাসাগর (Atlantic Ocean)।
 * পানি সবসময় উঁচু থেকে নিচু স্থানে বা সমান উচ্চতায় প্রবাহিত হয়।
 * আমাদের বের করতে হবে কোন কোন স্থানাঙ্ক (cell) থেকে পানি উভয় মহাসাগরে প্রবাহিত হতে পারে।
 * 
 * Optimal Approach (Reverse DFS/BFS):
 * প্রতিটি সেল থেকে পানি সমুদ্রে যাবে কিনা তা চেক করতে গেলে অনেক সময় লাগবে (O((RC)^2))।
 * এর চেয়ে ভালো উপায় হলো: আমরা সমুদ্র থেকে পানিকে পাহাড়ে উঠানোর চেষ্টা করব (Reverse logic)।
 * 
 * ১. প্যাসিফিক সমুদ্রের উপকূল (বাম কলাম ও উপরের রো) থেকে DFS শুরু করব।
 * ২. আটলান্টিক সমুদ্রের উপকূল (ডান কলাম ও নিচের রো) থেকে আরেকটি DFS শুরু করব।
 * ৩. DFS এ আমরা শুধু তখনই সামনের দিকে এগোব যখন পরের সেলের উচ্চতা বর্তমান সেলের চেয়ে বেশি বা সমান হয় (যেহেতু আমরা সমুদ্র থেকে পাহাড়ে উঠছি)।
 * ৪. যে সেলগুলো প্যাসিফিক এবং আটলান্টিক—উভয় DFS দ্বারাই ভিজিট হবে (reachable), তারাই আমাদের উত্তর।
 * 
 * Time Complexity: O(R * C)
 * Space Complexity: O(R * C) - Visited matrices and Recursion stack.
 */