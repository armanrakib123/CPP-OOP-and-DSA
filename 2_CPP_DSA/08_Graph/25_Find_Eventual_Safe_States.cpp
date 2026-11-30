#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int v = graph.size();
        vector<vector<int>> adjRev(v);
        vector<int> inDegree(v, 0);
        
        // ১. গ্রাফ রিভার্স করা
        for (int i = 0; i < v; i++) {
            // i -> it
            for (auto it : graph[i]) {
                // it -> i
                adjRev[it].push_back(i);
                inDegree[i]++; // i এর দিকে এজ আসছে
            }
        }
        
        queue<int> q;
        vector<int> safeNodes;
        
        // ২. In-degree 0 গুলো পুশ করা (These are originally Terminal Nodes)
        for (int i = 0; i < v; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        // ৩. BFS Topological Sort
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            safeNodes.push_back(node);
            
            for (auto it : adjRev[node]) {
                inDegree[it]--;
                if (inDegree[it] == 0) {
                    q.push(it);
                }
            }
        }
        
        // ৪. সর্ট করে রিটার্ন
        sort(safeNodes.begin(), safeNodes.end());
        return safeNodes;
    }
};

int main() {
    vector<vector<int>> graph = {{1, 2}, {2, 3}, {5}, {0}, {5}, {}, {}};
    
    Solution sol;
    vector<int> res = sol.eventualSafeNodes(graph);
    
    cout << "Safe States: ";
    for (int node : res) cout << node << " ";
    cout << endl;
    // Output: 2 4 5 6
    
    return 0;
}
























/*
 * Problem: 802. Find Eventual Safe States (LeetCode Medium) - **FAANG Topology**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি Directed Graph দেওয়া আছে। 
 * - একটি নোডকে "Terminal Node" বলা হয় যদি সেখান থেকে কোনো এজ বের না হয় (Out-degree 0)।
 * - একটি নোডকে "Safe Node" বলা হয় যদি সেখান থেকে শুরু করে যেকোনো পথে গেলে শেষ পর্যন্ত একটি Terminal Node এ গিয়ে থামে (অর্থাৎ, কোনো সাইকেলে না পড়ে)।
 * আমাদের সবগুলো Safe Node এর তালিকা (Ascending Order এ) রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Kahn's Algorithm - Reverse Graph Topology):
 * ১. প্রথমে গ্রাফটির সব এজের ডিরেকশন উল্টে (Reverse) একটি নতুন গ্রাফ `adjRev` বানাব।
 *    এতে করে যা আগে Terminal Node (Out-degree 0) ছিল, তা এখন In-degree 0 হয়ে যাবে।
 * ২. আমরা Kahn's Algorithm (Topological Sort) চালাব। 
 * ৩. যাদের In-degree 0 (অর্থাৎ অরিজিনাল গ্রাফের Terminal Nodes), তাদের কিউতে রাখব। 
 * ৪. BFS চালিয়ে তাদের নেইবারদের In-degree কমাব। যদি কারও In-degree 0 হয়, মানে সেও Safe, তাকে কিউতে ঢোকাব।
 * ৫. যারা সাইকেলের অংশ, তাদের In-degree কখনো 0 হবে না, তাই তারা কিউতে আসবেও না।
 * ৬. সবশেষে যারা যারা কিউতে এসেছে (যেগুলো safeNodes ভেক্টরে রাখা হয়েছে), তাদের সর্ট করে রিটার্ন করব।
 * 
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 */