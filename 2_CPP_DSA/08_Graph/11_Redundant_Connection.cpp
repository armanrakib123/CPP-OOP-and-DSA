#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    vector<int> parent;
    
    // Find with Path Compression
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    
    // Union
    void unite(int i, int j) {
        int rootI = find(i);
        int rootJ = find(j);
        if (rootI != rootJ) {
            parent[rootI] = rootJ;
        }
    }

public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        parent.resize(n + 1);
        
        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }
        
        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            
            // যদি আগে থেকেই একই সেটে থাকে, তবে এটি রিডান্ড্যান্ট
            if (find(u) == find(v)) {
                return {u, v};
            }
            
            // একই সেটে না থাকলে যুক্ত করো
            unite(u, v);
        }
        
        return {};
    }
};

int main() {
    vector<vector<int>> edges = {{1, 2}, {1, 3}, {2, 3}};
    
    Solution sol;
    vector<int> res = sol.findRedundantConnection(edges);
    cout << "Redundant Connection: [" << res[0] << ", " << res[1] << "]" << endl; 
    // Output: [2, 3]
    
    return 0;
}



























/*
 * Problem: 684. Redundant Connection (LeetCode Medium) - **FAANG Important**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি গ্রাফ দেওয়া আছে যা মূলত একটি ট্রি ছিল, কিন্তু এতে একটি অতিরিক্ত এজ (Edge) যোগ করায় একটি সাইকেল তৈরি হয়েছে।
 * আমাদের সেই অতিরিক্ত এজটি খুঁজে বের করতে হবে যা সরালে গ্রাফটি আবার একটি ভ্যালিড ট্রি হবে। 
 * একাধিক উত্তর থাকলে, ইনপুটে যে এজটি সবার শেষে দেওয়া আছে সেটি রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Union-Find / Disjoint Set):
 * সাইকেল ডিটেকশনের জন্য Union-Find সবচেয়ে পারফেক্ট।
 * ১. প্রথমে প্রতিটি নোডের প্যারেন্ট সে নিজেই হবে (`parent[i] = i`)।
 * ২. প্রতিটি এজের `(u, v)` জন্য আমরা চেক করব `u` এবং `v` এর আল্টিমেট প্যারেন্ট (রুট) এক কি না।
 * ৩. যদি রুট আলাদা হয়, তবে আমরা তাদের `Union` করব (একটির প্যারেন্ট অন্যটিকে বানাব)।
 * ৪. যদি রুট একই হয়, তার মানে `u` এবং `v` আগে থেকেই যুক্ত ছিল, এবং বর্তমান এজটি একটি সাইকেল তৈরি করছে! 
 *    যেহেতু আমরা সিকোয়েন্সিয়ালি এজগুলো প্রসেস করছি, প্রথম যে এজটিতে সাইকেল পাব, সেটিই আমাদের উত্তর।
 * 
 * Time Complexity: O(N * alpha(N)) ~ O(N) - Union-Find এর প্রায় কনস্ট্যান্ট টাইম।
 * Space Complexity: O(N) - Parent অ্যারের জন্য।
 */