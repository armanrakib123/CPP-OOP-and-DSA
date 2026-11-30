#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    void wallsAndGates(vector<vector<int>>& rooms) {
        if (rooms.empty()) return;
        
        int rows = rooms.size();
        int cols = rooms[0].size();
        int INF = 2147483647;
        
        queue<pair<int, int>> q;
        
        // ১. সবগুলো গেট কিউতে অ্যাড করা
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (rooms[i][j] == 0) {
                    q.push({i, j});
                }
            }
        }
        
        vector<pair<int, int>> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        
        // ২. Multi-Source BFS
        while (!q.empty()) {
            auto curr = q.front();
            q.pop();
            
            int r = curr.first;
            int c = curr.second;
            
            // চারদিকে যাওয়া
            for (auto dir : dirs) {
                int nr = r + dir.first;
                int nc = c + dir.second;
                
                // যদি বাউন্ডারির ভেতরে থাকে এবং সেটি একটি অব্যবহৃত খালি ঘর হয়
                if (nr >= 0 && nc >= 0 && nr < rows && nc < cols && rooms[nr][nc] == INF) {
                    rooms[nr][nc] = rooms[r][c] + 1; // দূরত্ব আপডেট
                    q.push({nr, nc}); // পরবর্তী ধাপের জন্য কিউতে যোগ
                }
            }
        }
    }
};

int main() {
    int INF = 2147483647;
    vector<vector<int>> rooms = {
        {INF,  -1,  0,  INF},
        {INF, INF, INF,  -1},
        {INF,  -1, INF,  -1},
        {  0,  -1, INF, INF}
    };
    
    Solution sol;
    sol.wallsAndGates(rooms);
    
    cout << "Walls and Gates Distances:\n";
    for (int i = 0; i < rooms.size(); i++) {
        for (int j = 0; j < rooms[0].size(); j++) {
            if (rooms[i][j] == INF) cout << "I ";
            else if (rooms[i][j] == -1) cout << "W ";
            else cout << rooms[i][j] << " ";
        }
        cout << "\n";
    }
    // Output:
    // 3 W 0 1 
    // 2 2 1 W 
    // 1 W 2 W 
    // 0 W 3 4 
    
    return 0;
}



























/*
 * Problem: 286. Walls and Gates (LeetCode Medium / Premium) - **FAANG Multi-Source BFS**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি 2D গ্রিড দেওয়া আছে যেখানে:
 * -1 মানে দেয়াল (Wall)
 * 0 মানে গেট (Gate)
 * INF (2147483647) মানে খালি ঘর (Empty Room)
 * 
 * আমাদের প্রতিটি খালি ঘর থেকে তার নিকটবর্তী গেটের দূরত্ব বের করে খালি ঘরে আপডেট করতে হবে। 
 * 
 * Optimal Approach (Multi-Source BFS):
 * এটি হুবহু Rotting Oranges এর মতো। প্রতিটি খালি ঘর থেকে গেট খোঁজার বদলে (যা O((RC)^2) হবে), 
 * আমরা সবগুলো গেট থেকে শুরু করে চারদিকে (BFS) দূরত্ব আপডেট করব। এটি অনেক ফাস্ট।
 * 
 * ১. প্রথমে সবগুলো গেটের (0) স্থানাঙ্ক Queue তে পুশ করব।
 * ২. Queue থেকে একেকটি পজিশন বের করে চারপাশের খালি ঘরে যাব।
 * ৩. যদি খালি ঘরের মান INF হয়, তার মানে আমরা সেখানে প্রথমবার পৌঁছালাম। তাই তার মান `বর্তমান সেলের মান + 1` করে আপডেট করব এবং তাকে Queue তে পুশ করব।
 * 
 * Time Complexity: O(R * C)
 * Space Complexity: O(R * C)
 */