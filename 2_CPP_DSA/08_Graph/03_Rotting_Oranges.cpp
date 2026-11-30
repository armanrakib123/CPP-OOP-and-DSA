#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        
        queue<pair<int, int>> q;
        int freshCount = 0;
        
        // ১. পচা কমলাগুলো কিউতে ঢোকানো এবং তাজা কমলা গোনা
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    freshCount++;
                }
            }
        }
        
        // যদি তাজা কমলাই না থাকে
        if (freshCount == 0) return 0;
        
        int minutes = 0;
        vector<pair<int, int>> directions = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        
        // ২. Multi-Source BFS
        while (!q.empty()) {
            int sz = q.size();
            bool rottedAny = false;
            
            for (int i = 0; i < sz; i++) {
                auto curr = q.front();
                q.pop();
                
                int r = curr.first;
                int c = curr.second;
                
                // ৪ দিকে চেক করা
                for (auto dir : directions) {
                    int nr = r + dir.first;
                    int nc = c + dir.second;
                    
                    // যদি তাজা কমলা পাওয়া যায়
                    if (nr >= 0 && nc >= 0 && nr < rows && nc < cols && grid[nr][nc] == 1) {
                        grid[nr][nc] = 2; // কমলাটি পচিয়ে দেওয়া হলো
                        freshCount--;
                        q.push({nr, nc});
                        rottedAny = true;
                    }
                }
            }
            
            // যদি এই লেভেলে অন্তত একটি কমলা পচে, তাহলে সময় বাড়ানো
            if (rottedAny) {
                minutes++;
            }
        }
        
        // ৩. যদি এখনও তাজা কমলা থেকে যায়
        return freshCount == 0 ? minutes : -1;
    }
};

int main() {
    vector<vector<int>> grid = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1}
    };
    
    Solution sol;
    cout << "Minutes to Rot All: " << sol.orangesRotting(grid) << endl; 
    // Output: 4
    
    return 0;
}
























/*
 * Problem: 994. Rotting Oranges (LeetCode Medium) - **FAANG Multi-Source BFS**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * গ্রিডে 0 (খালি), 1 (তাজা কমলা), এবং 2 (পচা কমলা) আছে। 
 * প্রতি মিনিটে একটি পচা কমলা তার চারপাশের (উপর, নিচ, ডানে, বামে) তাজা কমলাকে পচিয়ে দেয়।
 * সব কমলা পচতে কত মিনিট সময় লাগবে তা বের করতে হবে। যদি সব কমলা পচানো সম্ভব না হয় তবে -1 রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Multi-Source BFS):
 * যেহেতু পচন একই সাথে অনেকগুলো কমলা থেকে ছড়াতে পারে, এটি একটি "Multi-Source Shortest Path" প্রবলেম। তাই BFS সবচেয়ে ভালো সমাধান।
 * ১. প্রথমে পুরো গ্রিড স্ক্যান করে সবগুলো পচা কমলার (2) স্থানাঙ্ক Queue তে পুশ করব এবং মোট তাজা কমলার (1) সংখ্যা গুনে রাখব।
 * ২. এরপর BFS শুরু করব। প্রতি লেভেল/মিনিটে Queue থেকে কমলাগুলো পপ করে চারদিকের তাজা কমলাগুলোকে পচিয়ে (2) আবার Queue তে পুশ করব এবং তাজা কমলার কাউন্ট কমাব।
 * ৩. BFS শেষে যদি তাজা কমলার কাউন্ট 0 হয়, তার মানে সব কমলা পচেছে, তখন মোট মিনিট রিটার্ন করব। 
 * ৪. যদি তাজা কমলার কাউন্ট > 0 থাকে, তবে সব কমলা পচেনি, তাই -1 রিটার্ন করব।
 * 
 * Time Complexity: O(R * C)
 * Space Complexity: O(R * C) - Queue এর জন্য।
 */