#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);
        
        // গ্রাফ তৈরি এবং ইন-ডিগ্রী হিসাব
        for (auto& pre : prerequisites) {
            adj[pre[1]].push_back(pre[0]);
            inDegree[pre[0]]++;
        }
        
        queue<int> q;
        // In-degree 0 ওয়ালা নোডগুলো কিউতে পুশ করা
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        int visitedCount = 0;
        
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            visitedCount++;
            
            for (int neighbor : adj[curr]) {
                inDegree[neighbor]--;
                if (inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        // যদি সবগুলো কোর্স ভিজিট করা যায়
        return visitedCount == numCourses;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> prerequisites = {{1, 0}};
    cout << "Can Finish (2 courses, [[1,0]]): " << (sol.canFinish(2, prerequisites) ? "Yes" : "No") << endl; // Output: Yes
    
    vector<vector<int>> prerequisites2 = {{1, 0}, {0, 1}};
    cout << "Can Finish (2 courses, [[1,0],[0,1]]): " << (sol.canFinish(2, prerequisites2) ? "Yes" : "No") << endl; // Output: No
    return 0;
}





















/*
 * Problem: 207. Course Schedule (LeetCode Medium) - **Kahn's Algorithm (BFS)**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কোর্স এবং প্রি-রিকুইজিট দেওয়া আছে। এটি একটি Directed Graph এর মতো। 
 * কোর্স সম্পন্ন করতে হলে গ্রাফটিতে কোনো সাইকেল (Cycle) থাকা যাবে না। 
 * অর্থাৎ এটি একটি Directed Acyclic Graph (DAG) হতে হবে।
 * আমরা Topological Sort এর জন্য BFS ভিত্তিক Kahn's Algorithm ব্যবহার করব।
 * 
 * Kahn's Algorithm:
 * ১. প্রতিটি নোডের ইন-ডিগ্রী (In-degree) বা কতটি ইনকামিং এজ আছে তা হিসাব করব।
 * ২. যেসব নোডের In-degree = 0 (কোনো প্রি-রিকুইজিট নেই), সেগুলোকে Queue তে পুশ করব।
 * ৩. Queue থেকে পপ করে তার প্রতিবেশী নোডগুলোর In-degree ১ করে কমিয়ে দেব।
 * ৪. কমাতে কমাতে যদি কোনো প্রতিবেশীর In-degree 0 হয়ে যায়, তবে তাকেও Queue তে পুশ করব।
 * ৫. যদি আমরা মোট কোর্সের সমান নোড প্রসেস করতে পারি, তবে সাইকেল নেই (True), না হলে সাইকেল আছে (False)।
 * 
 * Time Complexity: O(V + E) - যেখানে V হলো কোর্স সংখ্যা এবং E হলো এজের সংখ্যা।
 * Space Complexity: O(V + E) - এডজাসেন্সি লিস্ট এবং ইন-ডিগ্রী অ্যারের জন্য।
 */