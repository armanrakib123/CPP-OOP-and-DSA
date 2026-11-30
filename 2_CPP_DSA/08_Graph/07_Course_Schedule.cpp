#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);
        
        // ১. গ্রাফ এবং In-degree তৈরি করা
        for (auto& pre : prerequisites) {
            int course = pre[0];
            int req = pre[1];
            adj[req].push_back(course); // req -> course
            inDegree[course]++;
        }
        
        queue<int> q;
        // ২. যাদের In-degree 0 তাদের কিউতে নেওয়া
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        int completedCourses = 0;
        
        // ৩. BFS Topological Sort
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            completedCourses++;
            
            for (int neighbor : adj[curr]) {
                inDegree[neighbor]--;
                // যদি In-degree 0 হয়
                if (inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        return completedCourses == numCourses;
    }
};

int main() {
    int numCourses = 2;
    vector<vector<int>> prerequisites = {{1, 0}};
    
    Solution sol;
    cout << "Can Finish Courses? " << (sol.canFinish(numCourses, prerequisites) ? "Yes" : "No") << endl; 
    // Output: Yes
    
    return 0;
}

























/*
 * Problem: 207. Course Schedule (LeetCode Medium) - **FAANG Important**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের numCourses সংখ্যক কোর্স আছে। কোর্স করার জন্য কিছু পূর্বশর্ত (prerequisites) আছে, 
 * যেমন [a, b] এর মানে হলো কোর্স 'a' করার আগে কোর্স 'b' করতে হবে। (b -> a)
 * আমাদের বলতে হবে সবগুলো কোর্স করা সম্ভব কি না।
 * 
 * এটি একটি Directed Graph এ Cycle (বৃত্ত) খোঁজার সমস্যা। যদি সাইকেল থাকে (যেমন a এর আগে b, আবার b এর আগে a), তবে কোর্স করা সম্ভব নয়।
 * 
 * Optimal Approach (Kahn's Algorithm - BFS Topological Sort):
 * ১. প্রথমে একটি Adjacency List (adj) তৈরি করব এবং প্রতিটি নোডের In-degree (কতগুলো এজ নোডে ঢুকছে) কাউন্ট করব।
 * ২. যাদের In-degree 0 (মানে যাদের কোনো পূর্বশর্ত নেই), তাদের Queue তে পুশ করব।
 * ৩. BFS চালাব: Queue থেকে নোড পপ করব, তার সাথে যুক্ত সব নেইবারের In-degree 1 কমাব।
 * ৪. যদি কোনো নেইবারের In-degree 0 হয়ে যায়, তবে তাকে Queue তে পুশ করব।
 * ৫. প্রতিবার পপ করার সময় `count` বাড়াব।
 * ৬. সবশেষে যদি `count == numCourses` হয়, তবে সাইকেল নেই (সব কোর্স সম্ভব)। নয়তো সাইকেল আছে।
 * 
 * Time Complexity: O(V + E) - যেখানে V হলো কোর্স সংখ্যা এবং E হলো prerequisites সংখ্যা।
 * Space Complexity: O(V + E)
 */