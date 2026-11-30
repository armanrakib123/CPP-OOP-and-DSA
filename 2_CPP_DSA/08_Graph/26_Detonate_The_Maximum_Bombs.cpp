#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;


class Solution {
private:
    int dfs(int curr, vector<vector<int>>& adj, vector<bool>& visited) {
        visited[curr] = true;
        int count = 1; // বর্তমান বোমাটি ফাটল
        
        for (int neighbor : adj[curr]) {
            if (!visited[neighbor]) {
                count += dfs(neighbor, adj, visited);
            }
        }
        
        return count;
    }

public:
    int maximumDetonation(vector<vector<int>>& bombs) {
        int n = bombs.size();
        vector<vector<int>> adj(n);
        
        // ১. গ্রাফ তৈরি
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                
                long long dx = bombs[i][0] - bombs[j][0];
                long long dy = bombs[i][1] - bombs[j][1];
                long long r = bombs[i][2];
                
                // যদি j বোমাটি i এর ব্যাসার্ধের ভেতরে থাকে
                if (dx * dx + dy * dy <= r * r) {
                    adj[i].push_back(j);
                }
            }
        }
        
        int maxBombs = 0;
        
        // ২. প্রতিটি বোমা থেকে DFS চালানো
        for (int i = 0; i < n; i++) {
            vector<bool> visited(n, false);
            maxBombs = max(maxBombs, dfs(i, adj, visited));
            
            // যদি একবারেই সবগুলো বোমা ফেটে যায়, তবে আর চেক করার দরকার নেই
            if (maxBombs == n) return n;
        }
        
        return maxBombs;
    }
};

int main() {
    vector<vector<int>> bombs = {{2, 1, 3}, {6, 1, 4}};
    
    Solution sol;
    cout << "Max Detonated Bombs: " << sol.maximumDetonation(bombs) << endl; 
    // Output: 2
    
    return 0;
}



















/*
 * Problem: 2101. Detonate the Maximum Bombs (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কয়েকটি বোমা দেওয়া আছে। প্রতিটি বোমার `(x, y)` স্থানাঙ্ক এবং ব্লাস্ট ব্যাসার্ধ (radius `r`) আছে। 
 * একটি বোমা ফাটলে তার ব্যাসার্ধের ভেতরে থাকা অন্য বোমারাও ফেটে যাবে (chain reaction)। 
 * আমাদের বের করতে হবে, যেকোনো ১টি বোমাকে ট্রিগার করলে সর্বোচ্চ কতগুলো বোমা ফাটানো সম্ভব।
 * 
 * Optimal Approach (Directed Graph + DFS):
 * ১. প্রথমে একটি Directed Graph তৈরি করব। 
 *    বোমা i থেকে বোমা j তে একটি ডিরেক্টেড এজ থাকবে যদি বোমা j, বোমা i এর ব্যাসার্ধের ভেতরে থাকে।
 *    শর্ত: (xi - xj)^2 + (yi - yj)^2 <= ri^2
 * ২. এরপর প্রতিটি বোমা থেকে আলাদাভাবে DFS/BFS চালিয়ে দেখব কয়টি বোমা ফাটানো যায়।
 * ৩. সবগুলোর মধ্যে সর্বোচ্চ সংখ্যাটি (Max Count) রিটার্ন করব।
 * 
 * Time Complexity: O(N^2 + N^3) -> O(N^3) (DFS from each node, N <= 100)
 * Space Complexity: O(N^2) - Graph adjacency list.
 */