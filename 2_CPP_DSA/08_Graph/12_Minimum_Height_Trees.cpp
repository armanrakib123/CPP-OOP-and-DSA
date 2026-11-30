#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        if (n == 1) return {0};
        
        vector<vector<int>> adj(n);
        vector<int> degree(n, 0);
        
        for (auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
            degree[edge[0]]++;
            degree[edge[1]]++;
        }
        
        queue<int> q;
        // ১. সব লিফ নোড কিউতে পুশ করা
        for (int i = 0; i < n; i++) {
            if (degree[i] == 1) {
                q.push(i);
            }
        }
        
        int remainingNodes = n;
        
        // ২. কেন্দ্র না পাওয়া পর্যন্ত লিফ রিমুভ করা
        while (remainingNodes > 2) {
            int sz = q.size();
            remainingNodes -= sz;
            
            for (int i = 0; i < sz; i++) {
                int curr = q.front();
                q.pop();
                
                for (int neighbor : adj[curr]) {
                    degree[neighbor]--;
                    if (degree[neighbor] == 1) {
                        q.push(neighbor);
                    }
                }
            }
        }
        
        // ৩. কিউতে অবশিষ্ট নোডগুলোই হলো উত্তর
        vector<int> result;
        while (!q.empty()) {
            result.push_back(q.front());
            q.pop();
        }
        
        return result;
    }
};

int main() {
    int n = 4;
    vector<vector<int>> edges = {{1, 0}, {1, 2}, {1, 3}};
    
    Solution sol;
    vector<int> res = sol.findMinHeightTrees(n, edges);
    
    cout << "Roots for Minimum Height Trees: ";
    for (int r : res) cout << r << " ";
    cout << endl;
    // Output: 1
    
    return 0;
}





















/*
 * Problem: 310. Minimum Height Trees (LeetCode Medium) - **FAANG Topological Sort**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * `n` টি নোড সম্বলিত একটি ট্রি দেওয়া আছে। আমরা যেকোনো নোডকে রুট বানাতে পারি। 
 * রুট বানানোর পর যে ট্রির উচ্চতা সবচেয়ে কম হবে, তাকে Minimum Height Tree (MHT) বলে।
 * আমাদের এমন সব রুটের তালিকা রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Topological Sort / Removing Leaves):
 * একটি ট্রিতে সর্বোচ্চ ১টি বা ২টি MHT রুট থাকতে পারে, যা ট্রির একেবারে কেন্দ্রে (center) অবস্থিত।
 * ১. প্রথমে যাদের মাত্র ১টি কানেকশন আছে (অর্থাৎ যারা লিফ নোড/পাতা), তাদের কিউতে পুশ করব।
 * ২. এরপর একে একে লিফ নোডগুলোকে গ্রাফ থেকে মুছে ফেলব এবং তাদের সাথে যুক্ত নোডের কানেকশন (Degree) ১ কমাব।
 * ৩. যদি কোনো নোডের Degree ১ হয়ে যায়, তার মানে সেও নতুন লিফ নোড হয়ে গেছে। তাকে কিউতে পুশ করব।
 * ৪. এভাবে ট্রির বাইরের অংশ (leaves) মুছতে মুছতে আমরা কেন্দ্রের দিকে যাব। 
 * ৫. যখন গ্রাফে মাত্র ১টি বা ২টি নোড বাকি থাকবে, তারাই হবে আমাদের MHT এর রুট।
 * 
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 */