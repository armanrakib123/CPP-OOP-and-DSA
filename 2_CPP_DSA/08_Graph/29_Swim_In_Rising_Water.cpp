#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        
        // Min-Heap: {max_elevation_so_far, {r, c}}
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> minHeap;
        
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        
        minHeap.push({grid[0][0], {0, 0}});
        visited[0][0] = true;
        
        vector<pair<int, int>> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        
        while (!minHeap.empty()) {
            auto curr = minHeap.top();
            minHeap.pop();
            
            int time = curr.first;
            int r = curr.second.first;
            int c = curr.second.second;
            
            // ডেসটিনেশনে পৌঁছালে
            if (r == n - 1 && c == n - 1) return time;
            
            // চারদিকে মুভ করা
            for (auto dir : dirs) {
                int nr = r + dir.first;
                int nc = c + dir.second;
                
                if (nr >= 0 && nc >= 0 && nr < n && nc < n && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    // নতুন সেলে যাওয়ার জন্য সময়
                    int nextTime = max(time, grid[nr][nc]);
                    minHeap.push({nextTime, {nr, nc}});
                }
            }
        }
        
        return 0;
    }
};

int main() {
    vector<vector<int>> grid = {
        {0, 2},
        {1, 3}
    };
    
    Solution sol;
    cout << "Min Time to Swim: " << sol.swimInWater(grid) << endl; 
    // Output: 3
    
    return 0;
}


















/*
 * Problem: 778. Swim in Rising Water (LeetCode Hard) - **FAANG Hard Dijkstra's**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি N x N গ্রিড দেওয়া আছে। প্রতিটি সেলের মান তার উচ্চতা নির্দেশ করে।
 * `t` সময়ে পানির উচ্চতা `t` হয়। আমরা টপ-লেফট `(0, 0)` থেকে বটম-রাইট `(N-1, N-1)` এ যেতে চাই।
 * আমরা শুধু তখনই সাঁতার কেটে এক সেল থেকে অন্য সেলে যেতে পারব, যখন ওই দুটি সেলের উচ্চতা পানির বর্তমান উচ্চতার সমান বা কম হয়।
 * আমাদের বের করতে হবে, সর্বনিম্ন কত সময় (t) অপেক্ষা করলে আমরা গন্তব্যে পৌঁছাতে পারব।
 * 
 * Optimal Approach (Dijkstra's Algorithm):
 * এটি "Path With Minimum Effort" এর প্রায় অনুরূপ। 
 * আমরা এমন একটি পাথ খুঁজছি যার "সর্বোচ্চ উচ্চতা (Max Height)" সর্বনিম্ন। 
 * ১. Min-Heap এ `{max_time, {row, col}}` রাখব।
 * ২. `(0, 0)` থেকে শুরু করব, যার প্রাথমিক `max_time = grid[0][0]`।
 * ৩. চারদিকে মুভ করব। নতুন সেলে যাওয়ার জন্য প্রয়োজনীয় সময় হবে `max(বর্তমান max_time, grid[nr][nc])`।
 * ৪. এভাবে এগোতে থাকলে যখন আমরা `(N-1, N-1)` এ পৌঁছাব, সেটাই হবে সর্বনিম্ন সময়!
 * 
 * Time Complexity: O(N^2 log N) - N*N সেলস এবং হিপ অপারেশন।
 * Space Complexity: O(N^2)
 */