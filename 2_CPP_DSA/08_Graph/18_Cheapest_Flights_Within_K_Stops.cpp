#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>> adj(n);
        for (auto& f : flights) {
            adj[f[0]].push_back({f[1], f[2]}); // {neighbor, price}
        }
        
        // {stops, {node, current_cost}}
        queue<pair<int, pair<int, int>>> q;
        q.push({0, {src, 0}});
        
        vector<int> dist(n, 1e9);
        dist[src] = 0;
        
        while (!q.empty()) {
            auto curr = q.front();
            q.pop();
            
            int stops = curr.first;
            int node = curr.second.first;
            int cost = curr.second.second;
            
            // যদি স্টপ সংখ্যা K পার হয়ে যায়, তবে সামনের দিকে আর যাব না
            if (stops > k) continue;
            
            for (auto& neighbor : adj[node]) {
                int nextNode = neighbor.first;
                int price = neighbor.second;
                
                // যদি নতুন পথের খরচ কম হয়
                if (cost + price < dist[nextNode]) {
                    dist[nextNode] = cost + price;
                    q.push({stops + 1, {nextNode, dist[nextNode]}});
                }
            }
        }
        
        if (dist[dst] == 1e9) return -1;
        return dist[dst];
    }
};

int main() {
    int n = 4, src = 0, dst = 3, k = 1;
    vector<vector<int>> flights = {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}};
    
    Solution sol;
    cout << "Cheapest Flights: " << sol.findCheapestPrice(n, flights, src, dst, k) << endl; 
    // Output: 700 (0 -> 1 -> 3. Stops = 1, cost = 100+600=700)
    
    return 0;
}





















/*
 * Problem: 787. Cheapest Flights Within K Stops (LeetCode Medium) - **FAANG Important BFS/Dijkstra Variant**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * সোর্স `src` থেকে ডেসটিনেশন `dst` তে যেতে হবে, কিন্তু সর্বোচ্চ `K` টি স্টপেজ নেওয়া যাবে।
 * আমাদের এমন একটি পথ খুঁজতে হবে যার খরচ (cost) সর্বনিম্ন।
 * 
 * Optimal Approach (BFS with Level Control / Modified Dijkstra):
 * সাধারণত শর্টেস্ট পাথের জন্য Dijkstra ব্যবহার করা হয়। কিন্তু এখানে "সর্বোচ্চ K টি স্টপ" এর একটি শর্ত আছে।
 * তাই শুধুমাত্র কস্ট (cost) দিয়ে Min-Heap চালালে ভুল উত্তর আসতে পারে (কারণ কম কস্টের পাথে স্টপ বেশি থাকতে পারে)।
 * 
 * ১. আমরা সাধারণ Queue (BFS) ব্যবহার করব, যেখানে আমরা `{stops, node, cost}` রাখব। 
 * ২. আমরা লেভেল বাই লেভেল (স্টপ বাই স্টপ) এগোব। 
 * ৩. একটি `dist` অ্যারে ব্যবহার করব। যদি কোনো নেইবারে যাওয়ার খরচ বর্তমান দূরত্বের চেয়ে কম হয় এবং স্টপ সংখ্যা <= K হয়, তবে আমরা তা কিউতে পুশ করব।
 * ৪. যেহেতু Queue স্টপ অনুযায়ী এগোচ্ছে (0 stop, then 1 stop...), তাই Min-Heap এর দরকার নেই।
 * 
 * Time Complexity: O(E + V * K)
 * Space Complexity: O(V + E)
 */