#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void dfs(int curr, vector<vector<int>>& graph, vector<int>& path, vector<vector<int>>& result) {
        path.push_back(curr);
        
        // টার্গেটে পৌঁছালে
        if (curr == graph.size() - 1) {
            result.push_back(path);
        } else {
            // নেইবারগুলোতে যাওয়া
            for (int neighbor : graph[curr]) {
                dfs(neighbor, graph, path, result);
            }
        }
        
        // ব্যাকট্র্যাকিং (ফিরে আসার সময় নোড মুছে ফেলা)
        path.pop_back();
    }

public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        vector<vector<int>> result;
        vector<int> path;
        
        dfs(0, graph, path, result);
        
        return result;
    }
};

int main() {
    // 0 -> 1, 0 -> 2
    // 1 -> 3
    // 2 -> 3
    vector<vector<int>> graph = {{1, 2}, {3}, {3}, {}};
    
    Solution sol;
    vector<vector<int>> res = sol.allPathsSourceTarget(graph);
    
    cout << "All Paths from 0 to " << graph.size() - 1 << ":\n";
    for (auto& path : res) {
        for (int node : path) cout << node << " ";
        cout << "\n";
    }
    // Output: 
    // 0 1 3 
    // 0 2 3 
    
    return 0;
}























/*
 * Problem: 797. All Paths From Source to Target (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি Directed Acyclic Graph (DAG) দেওয়া আছে। 
 * সোর্স (0) থেকে টার্গেট (N-1) এ যাওয়ার সম্ভাব্য সকল পথ (All Paths) খুঁজে বের করতে হবে।
 * 
 * Optimal Approach (DFS / Backtracking):
 * যেহেতু আমাদের সকল পথ বের করতে হবে এবং গ্রাফটি Acyclic (কোনো সাইকেল নেই), 
 * তাই আমরা ব্যাকট্র্যাকিং সহ সিম্পল DFS ব্যবহার করতে পারি।
 * 
 * ১. একটি টেম্পোরারি লিস্ট `path` নেব। 0 থেকে DFS শুরু করব।
 * ২. বর্তমান নোডটি `path` এ পুশ করব।
 * ৩. যদি বর্তমান নোডটি টার্গেট (N-1) হয়, তবে `path` টিকে আমাদের মূল `result` এ অ্যাড করব।
 * ৪. এরপর বর্তমান নোডের নেইবারগুলোতে রিকার্সিভলি DFS কল করব।
 * ৫. DFS শেষে বর্তমান নোডটিকে `path` থেকে পপ (Backtrack) করে দেব, যাতে অন্য পথে এক্সপ্লোর করা যায়।
 * 
 * Time Complexity: O(2^V * V) - ওয়ার্স্ট কেসে O(2^V) সংখ্যক পথ থাকতে পারে, এবং প্রতিটি পথ কপি করতে O(V) সময় লাগে।
 * Space Complexity: O(V) - রিকার্সন স্ট্যাক এবং কারেন্ট পাথের জন্য।
 */