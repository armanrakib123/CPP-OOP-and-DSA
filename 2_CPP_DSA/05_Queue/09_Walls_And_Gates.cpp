#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    void wallsAndGates(vector<vector<int>>& rooms) {
        if (rooms.empty() || rooms[0].empty()) return;
        
        int rows = rooms.size();
        int cols = rooms[0].size();
        
        queue<pair<int, int>> q;
        const int INF = 2147483647;
        
        // Step 1: সবগুলো গেট (0) Queue তে ঢোকানো
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (rooms[i][j] == 0) {
                    q.push({i, j});
                }
            }
        }
        
        vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        
        // Step 2: Multi-source BFS
        while (!q.empty()) {
            auto curr = q.front();
            q.pop();
            
            int r = curr.first;
            int c = curr.second;
            
            // ৪ দিকে চেক করা
            for (auto dir : directions) {
                int nr = r + dir.first;
                int nc = c + dir.second;
                
                // বাউন্ডারির ভেতরে এবং যদি ঘরটি ফাঁকা (INF) হয়
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && rooms[nr][nc] == INF) {
                    // আগের ঘরের দূরত্বের সাথে ১ যোগ করে আপডেট করা
                    rooms[nr][nc] = rooms[r][c] + 1;
                    q.push({nr, nc}); // নতুন ঘরটি কিউতে যোগ করা
                }
            }
        }
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    const int INF = 2147483647;
    vector<vector<int>> rooms = {
        {INF, -1, 0, INF},
        {INF, INF, INF, -1},
        {INF, -1, INF, -1},
        {0, -1, INF, INF}
    };
    
    sol.wallsAndGates(rooms);
    
    cout << "Distances to Nearest Gates: " << endl;
    for (int i = 0; i < rooms.size(); i++) {
        for (int j = 0; j < rooms[0].size(); j++) {
            cout << rooms[i][j] << "\t";
        }
        cout << endl;
    }
    // Output:
    // 3  -1   0   1
    // 2   2   1  -1
    // 1  -1   2  -1
    // 0  -1   3   4
    
    return 0;
}























/*
 * Problem: 286. Walls and Gates (LeetCode Medium / Premium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি 2D গ্রিড দেওয়া আছে যেখানে:
 * -1 = দেওয়াল (Wall)
 * 0 = গেট (Gate)
 * INF = ফাঁকা ঘর (Empty room) - (INF কে 2147483647 হিসেবে দেওয়া থাকে)
 * আমাদের প্রতিটি ফাঁকা ঘর থেকে সবচেয়ে কাছের গেটের (Shortest distance to Gate) দূরত্ব বের করে গ্রিডটি আপডেট করতে হবে।
 * 
 * Optimal Approach (Multi-Source BFS):
 * এটি "Rotting Oranges" এর ঠিক বিপরীত কনসেপ্টের মতো, তবে লজিক হুবহু একই। 
 * আমরা প্রতিটি ফাঁকা ঘর থেকে গেট খুঁজলে অনেক সময় (O(N^2)) লাগবে। 
 * তার চেয়ে বরং আমরা সবগুলো "গেট (0)" থেকে একসাথে হাঁটা শুরু করব (Multi-Source BFS)।
 * - প্রথমে গ্রিড ট্রাভার্স করে সব গেটের পজিশন Queue তে রাখব।
 * - এরপর Queue থেকে বের করে চারপাশের ফাঁকা ঘরগুলোর দূরত্ব আপডেট করব (current_dist + 1)।
 * - যে ঘরগুলো আপডেট করা হলো, সেগুলোকে আবার Queue তে পুশ করব।
 * - যেহেতু এটি BFS, প্রথমবার যে ঘর আপডেট হবে, সেটিই তার শর্টেস্ট ডিস্টেন্স।
 * 
 * Time Complexity: O(R * C) - প্রতিটি সেল সর্বোচ্চ একবার ভিজিট হবে।
 * Space Complexity: O(R * C) - Queue এর জন্য।
 */