#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>

using namespace std;


class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        
        // Min-Heap: {weight, node_index}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        vector<bool> inMST(n, false);
        
        minHeap.push({0, 0});
        int mstCost = 0;
        int edgesUsed = 0;
        
        while (!minHeap.empty() && edgesUsed < n) {
            auto curr = minHeap.top();
            minHeap.pop();
            
            int weight = curr.first;
            int node = curr.second;
            
            if (inMST[node]) continue; // ইতিমধ্যে কানেক্টেড হলে বাদ
            
            inMST[node] = true;
            mstCost += weight;
            edgesUsed++;
            
            // অন্য সব আনভিজিটেড পয়েন্টের দূরত্ব বের করে হিপে পুশ করা
            for (int nextNode = 0; nextNode < n; nextNode++) {
                if (!inMST[nextNode]) {
                    int dist = abs(points[node][0] - points[nextNode][0]) + 
                               abs(points[node][1] - points[nextNode][1]);
                    minHeap.push({dist, nextNode});
                }
            }
        }
        
        return mstCost;
    }
};

int main() {
    vector<vector<int>> points = {{0,0}, {2,2}, {3,10}, {5,2}, {7,0}};
    
    Solution sol;
    cout << "Min Cost to Connect Points: " << sol.minCostConnectPoints(points) << endl; 
    // Output: 20
    
    return 0;
}























/*
 * Problem: 1584. Min Cost to Connect All Points (LeetCode Medium) - **FAANG MST Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু পয়েন্টের (x, y) স্থানাঙ্ক দেওয়া আছে। যেকোনো দুটি পয়েন্টের কানেকশন খরচ হলো তাদের ম্যানহাটন ডিস্ট্যান্স: |xi - xj| + |yi - yj|।
 * আমাদের এমনভাবে সব পয়েন্ট কানেক্ট করতে হবে যেন মোট খরচ (Total Cost) সর্বনিম্ন হয় এবং সব পয়েন্ট কানেক্টেড থাকে।
 * এটি মূলত "Minimum Spanning Tree (MST)" তৈরি করার সমস্যা।
 * 
 * Optimal Approach (Prim's Algorithm):
 * ১. একটি Min-Heap ব্যবহার করব যা `{cost, node}` স্টোর করবে।
 * ২. যেকোনো একটি নোড (যেমন 0) থেকে শুরু করব (cost = 0)।
 * ৩. হিপ থেকে সবচেয়ে কম খরচের নোডটি পপ করব। 
 * ৪. যদি এটি ইতিমধ্যে ভিজিট করা থাকে, তবে ইগনোর করব। নয়তো ভিজিটেড মার্ক করে খরচ যোগ করব।
 * ৫. এরপর এই নোড থেকে বাকি সব আনভিজিটেড নোডের দূরত্ব হিসাব করে হিপে পুশ করব।
 * ৬. যতক্ষণ না সব নোড ভিজিট করা হয়, এই প্রক্রিয়া চলবে।
 * 
 * (Kruskal's Algorithm দিয়েও করা যায়, তবে তার জন্য সব N^2 এজেস বের করে সর্ট করতে হয়। Prim's এখানে একটু বেশি মেমরি ফ্রেন্ডলি)।
 * 
 * Time Complexity: O(N^2 log N) - N টি পয়েন্ট, এবং Priority Queue তে N^2 এজ থাকতে পারে।
 * Space Complexity: O(N^2)
 */