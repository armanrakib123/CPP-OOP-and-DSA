#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    bool isSafe(int node, int color[], vector<vector<int>>& graph, int n, int col) {
        // এই নোডের সাথে যুক্ত সব নেইবার চেক করা
        for (int i = 0; i < n; i++) {
            // যদি i নোডটি current node এর সাথে যুক্ত থাকে এবং তার রং col এর সমান হয়
            if (graph[node][i] == 1 && color[i] == col) {
                return false;
            }
        }
        return true;
    }

    bool solve(int node, int color[], int m, int n, vector<vector<int>>& graph) {
        // Base case: সবগুলো নোড রং করা হয়ে গেছে
        if (node == n) {
            return true;
        }
        
        // 1 থেকে m পর্যন্ত রং বসানোর চেষ্টা করা
        for (int i = 1; i <= m; i++) {
            if (isSafe(node, color, graph, n, i)) {
                color[node] = i; // রং বসানো
                
                // পরের নোডের জন্য কল
                if (solve(node + 1, color, m, n, graph)) {
                    return true;
                }
                
                // Backtrack
                color[node] = 0;
            }
        }
        
        return false;
    }

public:
    bool graphColoring(bool graph[101][101], int m, int n) {
        // GFGs default input format to vector for standard C++ structure
        vector<vector<int>> adj(n, vector<int>(n, 0));
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                adj[i][j] = graph[i][j];
            }
        }
        
        int color[101] = {0}; // 0 মানে কোনো রং করা হয়নি
        return solve(0, color, m, n, adj);
    }
};

int main() {
    // Demonstration
    cout << "M-Coloring Problem: Standard Backtracking approach implemented." << endl;
    return 0;
}
























/*
 * Problem: M-Coloring Problem (GFG / Interview Classic) - **FAANG Graph Backtracking**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি আনডিরেক্টেড গ্রাফ এবং M টি ভিন্ন রং (colors) দেওয়া আছে। 
 * গ্রাফের প্রতিটি নোডকে এমনভাবে রং করতে হবে যেন পাশাপাশি যুক্ত (adjacent) কোনো দুটি নোডের রং এক না হয়।
 * এটি সম্ভব কিনা তা বের করতে হবে।
 * 
 * Optimal Approach (Backtracking):
 * ১. `solve(node)` ফাংশন ব্যবহার করব। 
 * ২. প্রতিটি নোডের জন্য 1 থেকে M পর্যন্ত রংগুলো একে একে বসানোর চেষ্টা করব।
 * ৩. `isSafe()` ফাংশন দিয়ে চেক করব: বর্তমান নোডের কোনো নেইবারের (neighbor) রং আমি যে রংটা বসাচ্ছি তার সমান কিনা।
 * ৪. যদি নিরাপদ (Safe) হয়, তবে রং বসিয়ে পরের নোডের জন্য `solve(node + 1)` কল করব।
 * ৫. যদি কোনো রং দিয়েই সলভ না হয়, তবে ব্যাকট্র্যাক করে রং মুছে (0) দেব এবং ফলস রিটার্ন করব।
 * 
 * Time Complexity: O(M^N) - যেখানে N হলো নোডের সংখ্যা। প্রতিটি নোডের M টি অপশন।
 * Space Complexity: O(N) - কালার ট্র্যাকিং অ্যারে এবং রিকার্সন স্ট্যাক।
 */