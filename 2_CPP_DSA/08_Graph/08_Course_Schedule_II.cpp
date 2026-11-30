#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);
        
        for (auto& pre : prerequisites) {
            int course = pre[0];
            int req = pre[1];
            adj[req].push_back(course);
            inDegree[course]++;
        }
        
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> order;
        
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr); // কোর্সের ক্রম সংরক্ষণ করা
            
            for (int neighbor : adj[curr]) {
                inDegree[neighbor]--;
                if (inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        if (order.size() == numCourses) {
            return order;
        } else {
            return {}; // সাইকেল থাকলে খালি অ্যারে
        }
    }
};

int main() {
    int numCourses = 4;
    vector<vector<int>> prerequisites = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
    
    Solution sol;
    vector<int> order = sol.findOrder(numCourses, prerequisites);
    
    cout << "Course Order: ";
    if (order.empty()) {
        cout << "Impossible";
    } else {
        for (int course : order) {
            cout << course << " ";
        }
    }
    cout << endl;
    // Output: 0 1 2 3 (অথবা 0 2 1 3)
    
    return 0;
}






















/*
 * Problem: 210. Course Schedule II (LeetCode Medium) - **FAANG Important**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি হুবহু Course Schedule I এর মতই। পার্থক্য শুধু হলো, এবার আমাদের একটি ভ্যালিড কোর্সের ক্রম (order) রিটার্ন করতে হবে।
 * যদি সব কোর্স করা সম্ভব না হয়, তবে খালি অ্যারে `{}` রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Kahn's Algorithm - BFS Topological Sort):
 * ১. In-degree এবং Adjacency list তৈরি করব।
 * ২. যাদের In-degree 0 তাদের কিউতে নেব।
 * ৩. BFS চালানোর সময় যে নোডটি কিউ থেকে পপ করব, সেটিকে আমাদের `result` অ্যারেতে যুক্ত করে দেব।
 * ৪. শেষে যদি `result.size() == numCourses` হয় তবে result রিটার্ন করব, না হলে খালি অ্যারে।
 * 
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 */