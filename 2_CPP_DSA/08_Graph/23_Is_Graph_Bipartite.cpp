#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
private:
    bool bfsCheck(vector<vector<int>>& graph, int startNode, vector<int>& color) {
        queue<int> q;
        q.push(startNode);
        color[startNode] = 1; // 1 দিয়ে কালার শুরু করলাম
        
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            
            for (int neighbor : graph[curr]) {
                // যদি আনকালারড হয়
                if (color[neighbor] == 0) {
                    color[neighbor] = -color[curr]; // বিপরীত কালার
                    q.push(neighbor);
                } 
                // যদি একই কালার হয়
                else if (color[neighbor] == color[curr]) {
                    return false;
                }
            }
        }
        return true;
    }

public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, 0); // 0 means uncolored
        
        // ডিসকানেক্টেড গ্রাফের জন্য লুপ
        for (int i = 0; i < n; i++) {
            if (color[i] == 0) {
                if (!bfsCheck(graph, i, color)) {
                    return false;
                }
            }
        }
        
        return true;
    }
};

int main() {
    vector<vector<int>> graph = {{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}};
    
    Solution sol;
    cout << "Is Bipartite? " << (sol.isBipartite(graph) ? "Yes" : "No") << endl; 
    // Output: No (কারণ 0, 1, 2 মিলে একটি ত্রিভুজ/সাইকেল তৈরি করেছে যার নোড সংখ্যা বিজোড়। বিজোড় সাইকেল Bipartite হতে পারে না।)
    
    return 0;
}






















/*
 * Problem: 785. Is Graph Bipartite? (LeetCode Medium) - **FAANG Graph Concept**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি Bipartite Graph হলো এমন একটি গ্রাফ যার নোডগুলোকে দুটি সেটে (Set A, Set B) এমনভাবে ভাগ করা যায়,
 * যেন গ্রাফের প্রতিটি এজের (edge) একটি প্রান্ত Set A তে থাকে এবং অন্য প্রান্ত Set B তে থাকে।
 * সহজ কথায়, আমরা যদি নোডগুলোকে ২টি রং দিয়ে রাঙাই, তবে কোনো দুটি যুক্ত (adjacent) নোডের রং একই হবে না।
 * 
 * Optimal Approach (BFS Graph Coloring):
 * ১. একটি `color` অ্যারে নেব (0 = Uncolored, 1 = Color A, -1 = Color B)।
 * ২. গ্রাফটি ডিসকানেক্টেডও হতে পারে, তাই প্রতিটি আনভিজিটেড (uncolored) নোড থেকে BFS চালাব।
 * ৩. কিউ থেকে বর্তমান নোডটি বের করব। তার নেইবারদের রং চেক করব:
 *    - যদি নেইবারের রং না থাকে (0), তবে আমরা বর্তমান নোডের বিপরীত রং দিয়ে তাকে রাঙিয়ে কিউতে পুশ করব।
 *    - যদি নেইবারের রং বর্তমান নোডের রঙের সমান হয়, তার মানে এটি Bipartite নয়! আমরা `false` রিটার্ন করব।
 * 
 * Time Complexity: O(V + E)
 * Space Complexity: O(V)
 */