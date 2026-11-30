#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        if (grid.empty()) return 0;
        
        int rows = grid.size();
        int cols = grid[0].size();
        
        queue<pair<int, int>> q;
        int freshCount = 0;
        
        // Step 1: Initial state setup
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j}); // পচা কমলাগুলো কিউতে অ্যাড করা
                } else if (grid[i][j] == 1) {
                    freshCount++;   // ভালো কমলার হিসেব রাখা
                }
            }
        }
        
        // যদি শুরুতেই কোনো ভালো কমলা না থাকে
        if (freshCount == 0) return 0;
        
        int minutes = 0;
        vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; // Up, Down, Left, Right
        
        // Step 2: Multi-source BFS
        while (!q.empty()) {
            int size = q.size();
            bool rottedAny = false; // এই মিনিটে কোনো কমলা পচেছে কিনা
            
            // বর্তমান মিনিটের (লেভেলের) সব পচা কমলা প্রসেস করা
            for (int i = 0; i < size; i++) {
                auto curr = q.front();
                q.pop();
                
                int r = curr.first;
                int c = curr.second;
                
                // ৪ দিকে চেক করা
                for (auto dir : directions) {
                    int nr = r + dir.first;
                    int nc = c + dir.second;
                    
                    // বাউন্ডারির ভেতরে এবং ভালো কমলা হলে
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                        grid[nr][nc] = 2; // পচিয়ে দেওয়া হলো
                        freshCount--;
                        q.push({nr, nc});
                        rottedAny = true;
                    }
                }
            }
            
            if (rottedAny) minutes++;
        }
        
        // যদি সব ভালো কমলা পচে গিয়ে থাকে
        return freshCount == 0 ? minutes : -1;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<vector<int>> grid = {
        {2,1,1},
        {1,1,0},
        {0,1,1}
    };
    cout << "Minutes to Rot: " << sol.orangesRotting(grid) << endl; // Output: 4
    
    return 0;
}























/*
 * Problem: 994. Rotting Oranges (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি 2D গ্রিড দেওয়া আছে যেখানে: 
 * 0 = ফাঁকা জায়গা, 1 = ভালো কমলা, 2 = পচা কমলা।
 * প্রতি মিনিটে একটি পচা কমলা তার চারপাশের (উপরে, নিচে, বামে, ডানে) ভালো কমলাকে পচিয়ে দেয়।
 * আমাদের বের করতে হবে যে সব ভালো কমলা পচে যেতে কত মিনিট সময় লাগবে। যদি কোনো কমলা থেকে যায় যা পচানো সম্ভব না, তবে -1 রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Multi-Source BFS):
 * এটি একটি ক্ল্যাসিক গ্রাফের শর্টেস্ট পাথ সমস্যা।
 * যেহেতু গ্রিডে শুরুতে একাধিক পচা কমলা (2) থাকতে পারে, আমাদের "Multi-Source BFS" ব্যবহার করতে হবে।
 * ১. প্রথমে গ্রিড ট্রাভার্স করে সব পচা কমলার পজিশন (row, col) Queue তে পুশ করব। 
 *    আর মোট ভালো কমলার (fresh) কাউন্ট রাখব।
 * ২. এরপর Queue থেকে পচা কমলা বের করে চারপাশের ভালো কমলাকে পচাব (মান 2 করব) 
 *    এবং নতুন পচা কমলার পজিশন Queue তে পুশ করব।
 * ৩. লেভেল বাই লেভেল (মিনিট বাই মিনিট) এই কাজ করব। 
 * ৪. শেষে যদি fresh কমলার কাউন্ট 0 হয়, তবে মোট সময় রিটার্ন করব। না হলে -1।
 * 
 * Time Complexity: O(R * C) - প্রতিটি সেল সর্বোচ্চ একবার ভিজিট হবে।
 * Space Complexity: O(R * C) - Queue এর জন্য।
 */