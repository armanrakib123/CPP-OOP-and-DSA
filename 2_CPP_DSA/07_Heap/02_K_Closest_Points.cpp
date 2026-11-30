#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        // Max-Heap: {distance, vector_representing_point}
        priority_queue<pair<int, vector<int>>> maxHeap;
        
        for (auto& point : points) {
            int x = point[0];
            int y = point[1];
            // দূরত্বের বর্গ (x^2 + y^2)
            int distSquared = (x * x) + (y * y);
            
            // হিপে যোগ করা
            maxHeap.push({distSquared, point});
            
            // হিপের সাইজ K এর বেশি হলে দূরের পয়েন্টটি বাদ দেওয়া
            if (maxHeap.size() > k) {
                maxHeap.pop();
            }
        }
        
        vector<vector<int>> result;
        // হিপ থেকে বের করে রেজাল্ট তৈরি করা
        while (!maxHeap.empty()) {
            result.push_back(maxHeap.top().second);
            maxHeap.pop();
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> points = {{3, 3}, {5, -1}, {-2, 4}};
    int k = 2;
    vector<vector<int>> res = sol.kClosest(points, k);
    
    cout << "K Closest Points: \n";
    for (auto& p : res) {
        cout << "[" << p[0] << ", " << p[1] << "]\n";
    }
    // Output: [-2, 4], [3, 3] 
    return 0;
}


















/*
 * Problem: 973. K Closest Points to Origin (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের বেশ কয়েকটি স্থানাঙ্ক (x, y) দেওয়া আছে। মূলবিন্দু (0, 0) থেকে ইউক্লিডিয়ান দূরত্বের ভিত্তিতে সবচেয়ে কাছের K টি স্থানাঙ্ক বের করতে হবে।
 * দূরত্ব = sqrt(x^2 + y^2)। যেহেতু আমাদের শুধুমাত্র তুলনা করতে হবে, তাই রুট ওভার (sqrt) না করে শুধু x^2 + y^2 হিসাব করলেই চলবে।
 * 
 * Optimal Approach (Max-Heap):
 * যেহেতু আমাদের "সবচেয়ে কাছের" বা ছোট দূরত্ব দরকার, তাই আমরা Max-Heap ব্যবহার করব।
 * ১. একটি Max-Heap তৈরি করব যেখানে আমরা {দূরত্ব, স্থানাঙ্কের_ইনডেক্স} পেয়ার রাখব।
 * ২. প্রতিটি স্থানাঙ্কের দূরত্ব হিসাব করে হিপে পুশ করব।
 * ৩. হিপের সাইজ K এর চেয়ে বড় হয়ে গেলে, সবচেয়ে বড় দূরত্বটি পপ করে দেব (কারণ আমাদের কাছের/ছোট দূরত্ব দরকার)।
 * ৪. সবশেষে হিপে যে K টি পয়েন্ট থাকবে, সেগুলোই সবচেয়ে কাছের।
 * 
 * Time Complexity: O(N log K)
 * Space Complexity: O(K)
 */