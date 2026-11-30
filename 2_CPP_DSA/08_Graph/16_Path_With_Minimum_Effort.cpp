#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();
        
        // Min-Heap: {effort, {r, c}}
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> minHeap;
        
        vector<vector<int>> dist(rows, vector<int>(cols, 1e9));
        
        minHeap.push({0, {0, 0}});
        dist[0][0] = 0;
        
        vector<pair<int, int>> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        
        while (!minHeap.empty()) {
            auto curr = minHeap.top();
            minHeap.pop();
            
            int effort = curr.first;
            int r = curr.second.first;
            int c = curr.second.second;
            
            // যদি গন্তব্যে পৌঁছে যাই
            if (r == rows - 1 && c == cols - 1) return effort;
            
            // যদি পুরোনো/বড় কোনো এফোর্ট হিপ থেকে বের হয়, তা ইগনোর করব
            if (effort > dist[r][c]) continue;
            
            // চারদিকে যাওয়া
            for (auto dir : dirs) {
                int nr = r + dir.first;
                int nc = c + dir.second;
                
                if (nr >= 0 && nc >= 0 && nr < rows && nc < cols) {
                    // নতুন এফোর্ট হলো বর্তমান পথের ম্যাক্সিমাম উচ্চতার পার্থক্য
                    int newEffort = max(effort, abs(heights[r][c] - heights[nr][nc]));
                    
                    // যদি ছোট এফোর্টের পাথ পাই
                    if (newEffort < dist[nr][nc]) {
                        dist[nr][nc] = newEffort;
                        minHeap.push({newEffort, {nr, nc}});
                    }
                }
            }
        }
        
        return 0; // Unreachable
    }
};

int main() {
    vector<vector<int>> heights = {
        {1, 2, 2},
        {3, 8, 2},
        {5, 3, 5}
    };
    
    Solution sol;
    cout << "Minimum Effort Path: " << sol.minimumEffortPath(heights) << endl; 
    // Output: 2 
    // Path: 1 -> 3 -> 5 -> 3 -> 5
    
    return 0;
}



























/*
 * Problem: 1631. Path With Minimum Effort (LeetCode Medium) - **FAANG Dijkstra's Application**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি 2D গ্রিড দেওয়া আছে যেখানে প্রতিটি সেলের মান তার উচ্চতা নির্দেশ করে।
 * টপ-লেফট থেকে বটম-রাইটে যাওয়ার এমন একটি পাথ বের করতে হবে যার "Maximum Absolute Difference" (Effort) সর্বনিম্ন হয়।
 * 
 * Optimal Approach (Dijkstra's Algorithm / Min-Heap):
 * যেহেতু আমাদের পাথগুলোর মধ্যে সর্বনিম্ন "ম্যাক্সিমাম এফোর্ট" বের করতে হবে, আমরা Dijkstra's Algorithm ব্যবহার করব।
 * ১. একটি Min-Heap এ `{effort, {row, col}}` রাখব, যাতে আমরা সবসময় সবচেয়ে কম এফোর্ট নিয়ে এগোতে পারি।
 * ২. একটি `dist` 2D অ্যারে রাখব যেখানে ইনফিনিটি (INF) সেট করা থাকবে। 
 * ৩. (0, 0) থেকে শুরু করব। চারদিকে যাওয়ার সময় নতুন এফোর্ট হবে `max(বর্তমান এফোর্ট, abs(পরের উচ্চতা - বর্তমান উচ্চতা))`।
 * ৪. যদি নতুন এফোর্ট `dist[nr][nc]` এর চেয়ে কম হয়, তবে `dist` আপডেট করব এবং হিপে পুশ করব।
 * ৫. যখন আমরা `(R-1, C-1)` এ পৌঁছাব, তখন ওই পথের এফোর্ট রিটার্ন করব।
 * 
 * Time Complexity: O(E log V) -> O(R*C log(R*C))
 * Space Complexity: O(R * C)
 */