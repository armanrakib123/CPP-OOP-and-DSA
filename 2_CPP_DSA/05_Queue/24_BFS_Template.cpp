#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class BFSTemplate {
public:
    void bfs(int startNode, const vector<vector<int>>& adjList) {
        int numNodes = adjList.size();
        vector<bool> visited(numNodes, false);
        queue<int> q;
        
        // শুরুর নোড ভিজিট করা এবং কিউতে পুশ করা
        visited[startNode] = true;
        q.push(startNode);
        
        cout << "BFS Traversal starting from node " << startNode << ": ";
        
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            
            cout << curr << " ";
            
            // প্রতিবেশীদের চেক করা
            for (int neighbor : adjList[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        cout << endl;
    }
};

int main() {
    // ৫টি নোডের গ্রাফের এডজাসেন্সি লিস্ট
    vector<vector<int>> adjList = {
        {1, 2},    // Node 0 connected to 1, 2
        {0, 3, 4}, // Node 1 connected to 0, 3, 4
        {0, 4},    // Node 2 connected to 0, 4
        {1},       // Node 3 connected to 1
        {1, 2}     // Node 4 connected to 1, 2
    };
    
    BFSTemplate bfsRunner;
    bfsRunner.bfs(0, adjList); // Output: 0 1 2 3 4
    
    return 0;
}




















/*
 * Topic: Standard BFS (Breadth-First Search) Master Template
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * গ্রাফ বা ট্রি ট্রাভার্স করার দুটি মূল উপায়ের একটি হলো BFS। 
 * BFS মূলত লেভেল বাই লেভেল (Level by Level) ঘুরে কাজ করে। 
 * এটি সবসময় Queue ডেটা স্ট্রাকচার ব্যবহার করে কাজ করে এবং কোনো নোড থেকে অন্য নোডের শর্টেস্ট পাথ বের করতে অত্যন্ত কার্যকর।
 * 
 * Template Components:
 * ১. Graph representation (Adjacency List)
 * ২. Queue for tracking next nodes to visit
 * ৩. Visited array/set to prevent infinite loops (since graphs can have cycles)
 */