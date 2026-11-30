#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // {node, weight}
        vector<vector<pair<int, int>>> adj(n + 1);
        for (auto& time : times) {
            adj[time[0]].push_back({time[1], time[2]});
        }
        
        vector<int> dist(n + 1, 1e9);
        // Min-Heap: {current_distance, node}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        
        dist[k] = 0;
        minHeap.push({0, k});
        
        while (!minHeap.empty()) {
            int d = minHeap.top().first;
            int node = minHeap.top().second;
            minHeap.pop();
            
            if (d > dist[node]) continue;
            
            // নেইবারগুলোতে যাওয়া
            for (auto& neighbor : adj[node]) {
                int nextNode = neighbor.first;
                int weight = neighbor.second;
                
                // রিলাক্সেশন
                if (dist[node] + weight < dist[nextNode]) {
                    dist[nextNode] = dist[node] + weight;
                    minHeap.push({dist[nextNode], nextNode});
                }
            }
        }
        
        int maxTime = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == 1e9) return -1; // Unreachable
            maxTime = max(maxTime, dist[i]);
        }
        
        return maxTime;
    }
};

int main() {
    vector<vector<int>> times = {{2, 1, 1}, {2, 3, 1}, {3, 4, 1}};
    int n = 4, k = 2;
    
    Solution sol;
    cout << "Network Delay Time: " << sol.networkDelayTime(times, n, k) << endl; 
    // Output: 2
    
    return 0;
}



























/*
 * Problem: 743. Network Delay Time (LeetCode Medium) - **FAANG Classic Dijkstra's**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * N টি নোড এবং কিছু ডিরেক্টেড এজ `[u, v, w]` (w হলো পৌঁছাতে লাগা সময়) দেওয়া আছে। 
 * একটি সোর্স নোড `k` থেকে সিগন্যাল পাঠানো হলে, সবগুলো নোডে সিগন্যাল পৌঁছাতে মোট কত সময় লাগবে তা বের করতে হবে।
 * যদি সব নোডে পৌঁছানো সম্ভব না হয় তবে -1 রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Dijkstra's Algorithm):
 * শর্টেস্ট পাথের জন্য Dijkstra-ই বেস্ট চয়েজ।
 * ১. প্রথমে Adjacency List তৈরি করব `{u -> {v, w}}`।
 * ২. একটি `dist` অ্যারে রাখব ইনফিনিটি (1e9) দিয়ে। `dist[k] = 0`।
 * ৩. Min-Heap এ `{time, node}` পুশ করে Dijkstra চালাব।
 * ৪. সব নোডের দূরত্ব আপডেট করার পর `dist` অ্যারেতে থাকা সর্বোচ্চ মানটিই (max element) হবে সব নোডে সিগন্যাল পৌঁছানোর মোট সময়।
 * ৫. যদি কোনো নোডের দূরত্ব ইনফিনিটি থেকে যায়, তার মানে সেখানে পৌঁছানো যায়নি (-1)।
 * 
 * Time Complexity: O(E log V)
 * Space Complexity: O(V + E)
 */