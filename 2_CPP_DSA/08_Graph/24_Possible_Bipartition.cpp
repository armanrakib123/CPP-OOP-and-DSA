#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
private:
    bool bfsCheck(vector<vector<int>>& adj, int startNode, vector<int>& color) {
        queue<int> q;
        q.push(startNode);
        color[startNode] = 1;
        
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            
            for (int neighbor : adj[curr]) {
                if (color[neighbor] == 0) {
                    color[neighbor] = -color[curr];
                    q.push(neighbor);
                } else if (color[neighbor] == color[curr]) {
                    return false; // দুই শত্রুর একই কালার (একই গ্রুপ)
                }
            }
        }
        return true;
    }

public:
    bool possibleBipartition(int n, vector<vector<int>>& dislikes) {
        // ১. গ্রাফ তৈরি (1-indexed)
        vector<vector<int>> adj(n + 1);
        for (auto& edge : dislikes) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }
        
        vector<int> color(n + 1, 0);
        
        // ২. Bipartite চেক
        for (int i = 1; i <= n; i++) {
            if (color[i] == 0) {
                if (!bfsCheck(adj, i, color)) {
                    return false;
                }
            }
        }
        
        return true;
    }
};

int main() {
    int n = 4;
    vector<vector<int>> dislikes = {{1, 2}, {1, 3}, {2, 4}};
    
    Solution sol;
    cout << "Is Possible Bipartition? " << (sol.possibleBipartition(n, dislikes) ? "Yes" : "No") << endl; 
    // Output: Yes (Group 1: {1, 4}, Group 2: {2, 3})
    
    return 0;
}





















/*
 * Problem: 886. Possible Bipartition (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের কাছে N জন মানুষের একটি গ্রুপ আছে। কিছু মানুষের মধ্যে শত্রুতা (dislikes) আছে। 
 * আমরা চাই মানুষগুলোকে দুটি আলাদা গ্রুপে ভাগ করতে, যেন কোনো শত্রু (dislikes pair) একই গ্রুপে না পড়ে।
 * 
 * Optimal Approach (Graph Bipartite Coloring):
 * এটি হুবহু "Is Graph Bipartite?" (Problem 23) এর মতোই। 
 * পার্থক্য শুধু এখানে আমাদের সরাসরি গ্রাফ দেওয়া নেই, `dislikes` অ্যারে দেওয়া আছে।
 * ১. প্রথমে `dislikes` ব্যবহার করে একটি Adjacency List (Graph) তৈরি করব। `[a, b]` মানে `a` এবং `b` এর মধ্যে একটি এজ আছে।
 * ২. এরপর পুরো গ্রাফের ওপর BFS বা DFS চালিয়ে চেক করব এটি Bipartite কি না।
 * 
 * Time Complexity: O(N + E) - যেখানে E হলো dislikes এর সংখ্যা।
 * Space Complexity: O(N + E)
 */