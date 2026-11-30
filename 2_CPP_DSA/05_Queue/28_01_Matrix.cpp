#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int rows = mat.size();
        int cols = mat[0].size();
        
        queue<pair<int, int>> q;
        vector<vector<int>> dist(rows, vector<int>(cols, -1));
        
        // Step 1: সব '0' পজিশন কিউতে ঢোকানো এবং ডিসট্যান্স 0 করা
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (mat[i][j] == 0) {
                    dist[i][j] = 0;
                    q.push({i, j});
                }
            }
        }
        
        vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        
        // Step 2: BFS চালানো
        while (!q.empty()) {
            auto curr = q.front();
            q.pop();
            
            int r = curr.first;
            int c = curr.second;
            
            for (auto dir : directions) {
                int nr = r + dir.first;
                int nc = c + dir.second;
                
                // বাউন্ডারির ভেতরে এবং যদি এখনো ডিস্ট্যান্স বের করা না হয়ে থাকে
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && dist[nr][nc] == -1) {
                    dist[nr][nc] = dist[r][c] + 1;
                    q.push({nr, nc});
                }
            }
        }
        
        return dist;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> mat = {
        {0,0,0},
        {0,1,0},
        {1,1,1}
    };
    vector<vector<int>> res = sol.updateMatrix(mat);
    
    cout << "Distance Matrix: " << endl;
    for (auto row : res) {
        for (int val : row) cout << val << " ";
        cout << endl;
    }
    // Output:
    // 0 0 0
    // 0 1 0
    // 1 2 1
    
    return 0;
}






















/*
 * Problem: 542. 01 Matrix (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি 0 এবং 1 এর 2D ম্যাট্রিক্স দেওয়া আছে। 
 * প্রতিটি সেলের জন্য সবচেয়ে কাছের 0 থেকে তার দূরত্ব (shortest distance to 0) বের করতে হবে।
 * 
 * Optimal Approach (Multi-Source BFS):
 * এটি হুবহু "Walls and Gates" বা "Rotting Oranges" এর মতোই।
 * আমরা সব '0' থেকে একসাথে হাঁটা শুরু করব।
 * ১. প্রথমে গ্রিড ট্রাভার্স করে সব '0' এর পজিশন Queue তে পুশ করব এবং তাদের দূরত্ব 0 সেট করব।
 *    আর সব '1' এর দূরত্ব INF (বা -1) সেট করব।
 * ২. এরপর Queue থেকে বের করে প্রতিবেশীদের যদি দূরত্ব -1 থাকে (এখনো প্রসেস করা হয়নি), 
 *    তবে তাদের দূরত্ব আপডেট করব (`curr_dist + 1`) এবং Queue তে পুশ করব।
 * 
 * Time Complexity: O(R * C)
 * Space Complexity: O(R * C)
 */