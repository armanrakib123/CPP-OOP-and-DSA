#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, adj, visited);
            }
        }
    }

public:
    int countComponents(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }
        
        vector<bool> visited(n, false);
        int components = 0;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                components++;
                dfs(i, adj, visited);
            }
        }
        
        return components;
    }
};

int main() {
    int n = 5;
    vector<vector<int>> edges = {{0, 1}, {1, 2}, {3, 4}};
    
    Solution sol;
    cout << "Number of Connected Components: " << sol.countComponents(n, edges) << endl; 
    // Output: 2 (Component 1: {0,1,2}, Component 2: {3,4})
    
    return 0;
}





















/*
 * Problem: 323. Number of Connected Components in an Undirected Graph (LeetCode Medium / Premium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * `n` টি নোড এবং আনডিরেক্টেড গ্রাফের এজগুলো দেওয়া আছে।
 * গ্রাফটিতে কতগুলো আলাদা কানেক্টেড কম্পোনেন্ট (বিচ্ছিন্ন অংশ) আছে তা বের করতে হবে।
 * 
 * Optimal Approach (DFS / Disjoint Set (Union Find)):
 * এটি "Number of Islands" এর গ্রাফ ভার্সন। আমরা DFS ব্যবহার করতে পারি:
 * ১. প্রথমে Adjacency List তৈরি করব।
 * ২. `visited` অ্যারে মেইনটেইন করব।
 * ৩. 0 থেকে n-1 পর্যন্ত লুপ চালাব। যদি কোনো নোড আনভিজিটেড থাকে, তবে একটি নতুন কম্পোনেন্ট শুরু হলো (count++) এবং সেই নোড থেকে DFS চালিয়ে পুরো কম্পোনেন্ট ভিজিট করব।
 * 
 * Union Find (Disjoint Set) দিয়েও করা যায় (যা O(E * alpha(N)) সময় নেয়), কিন্তু DFS বেশি ন্যাচারাল এখানে।
 * 
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 */