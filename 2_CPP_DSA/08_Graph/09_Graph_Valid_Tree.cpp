#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        // শর্ত ১: ট্রিতে ঠিক n-1 টি এজ থাকে
        if (edges.size() != n - 1) {
            return false;
        }
        
        vector<vector<int>> adj(n);
        for (auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }
        
        vector<bool> visited(n, false);
        queue<int> q;
        
        q.push(0);
        visited[0] = true;
        int visitedCount = 0;
        
        // শর্ত ২: গ্রাফটি কানেক্টেড কি না
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            visitedCount++;
            
            for (int neighbor : adj[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        
        return visitedCount == n;
    }
};

int main() {
    int n = 5;
    vector<vector<int>> edges = {{0, 1}, {0, 2}, {0, 3}, {1, 4}};
    
    Solution sol;
    cout << "Is Valid Tree? " << (sol.validTree(n, edges) ? "Yes" : "No") << endl; 
    // Output: Yes
    
    return 0;
}






















/*
 * Problem: 261. Graph Valid Tree (LeetCode Medium / Premium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * `n` টি নোড এবং কিছু এজেস (edges) দেওয়া আছে। গ্রাফটি কি একটি ভ্যালিড ট্রি (Valid Tree) গঠন করে?
 * একটি আনডিরেক্টেড গ্রাফ ট্রি হতে হলে দুটি শর্ত মানতে হবে:
 * ১. গ্রাফে কোনো সাইকেল (cycle) থাকা যাবে না।
 * ২. গ্রাফের সবগুলো নোড কানেক্টেড (connected) হতে হবে। 
 * 
 * একটি ম্যাথমেটিক্যাল শর্টকাট: একটি ভ্যালিড ট্রিতে ঠিক `n - 1` টি এজ থাকে। যদি তা না হয়, প্রথমেই false রিটার্ন করা যায়।
 * 
 * Optimal Approach (BFS / DFS Cycle Detection):
 * ১. প্রথমে `edges.size() == n - 1` চেক করব। 
 * ২. এরপর 0 থেকে শুরু করে BFS (বা DFS) চালাব এবং কতগুলো নোড ভিজিট করা যায় তা গুনব।
 * ৩. যেহেতু এজের সংখ্যা `n-1`, তাই যদি আমরা n টি নোডই ভিজিট করতে পারি, তবে এটি নিশ্চিত ট্রি (কোনো সাইকেল থাকতে পারে না, কারণ সাইকেল থাকলে সবগুলো ভিজিট করা যেত না বা এজ সংখ্যা বেশি হতো)।
 * 
 * Time Complexity: O(V + E) 
 * Space Complexity: O(V + E) 
 */