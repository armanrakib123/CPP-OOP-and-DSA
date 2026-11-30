#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <map>
#include <algorithm>

using namespace std;



class DisjointSet {
    vector<int> parent, size;
public:
    DisjointSet(int n) {
        parent.resize(n);
        size.resize(n, 1);
        for(int i = 0; i < n; i++) parent[i] = i;
    }
    
    int findUPar(int node) {
        if(node == parent[node]) return node;
        return parent[node] = findUPar(parent[node]); // Path compression
    }
    
    void unionBySize(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        
        if(size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        } else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};

class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        DisjointSet ds(n);
        
        // Email to Account Index mapping
        unordered_map<string, int> mapMailNode;
        
        // ১. ইমেইলগুলোকে Union করা
        for (int i = 0; i < n; i++) {
            for (int j = 1; j < accounts[i].size(); j++) {
                string mail = accounts[i][j];
                // যদি ইমেইলটি আগে না দেখা গিয়ে থাকে
                if (mapMailNode.find(mail) == mapMailNode.end()) {
                    mapMailNode[mail] = i;
                } else {
                    // ইমেইলটি আগে দেখা গেছে, তাই বর্তমান অ্যাকাউন্টকে আগের অ্যাকাউন্টের সাথে যুক্ত করো
                    ds.unionBySize(i, mapMailNode[mail]);
                }
            }
        }
        
        // ২. একই রুটের আন্ডারে ইমেইলগুলো গ্রুপ করা
        vector<vector<string>> mergedMail(n);
        for (auto it : mapMailNode) {
            string mail = it.first;
            int node = ds.findUPar(it.second);
            mergedMail[node].push_back(mail);
        }
        
        // ৩. রেজাল্ট তৈরি করা (Sort করে)
        vector<vector<string>> ans;
        for (int i = 0; i < n; i++) {
            if (mergedMail[i].empty()) continue;
            
            sort(mergedMail[i].begin(), mergedMail[i].end());
            
            vector<string> temp;
            temp.push_back(accounts[i][0]); // Name
            for (auto mail : mergedMail[i]) {
                temp.push_back(mail); // Sorted Emails
            }
            ans.push_back(temp);
        }
        
        return ans;
    }
};

int main() {
    vector<vector<string>> accounts = {
        {"John","johnsmith@mail.com","john_newyork@mail.com"},
        {"John","johnsmith@mail.com","john00@mail.com"},
        {"Mary","mary@mail.com"},
        {"John","johnnybravo@mail.com"}
    };
    
    Solution sol;
    vector<vector<string>> res = sol.accountsMerge(accounts);
    
    cout << "Merged Accounts:\n";
    for(auto& acc : res) {
        cout << "[ ";
        for(string s : acc) cout << s << ", ";
        cout << "]\n";
    }
    return 0;
}




























/*
 * Problem: 721. Accounts Merge (LeetCode Medium) - **FAANG Masterpiece**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু ইউজারের অ্যাকাউন্ট দেওয়া আছে। প্রতিটি অ্যাকাউন্টের প্রথমটি হলো নাম (Name) এবং বাকিগুলো ইমেইল (Emails)।
 * যদি একাধিক অ্যাকাউন্টে অন্তত একটি ইমেইল কমন থাকে, তার মানে তারা একই ব্যক্তি। 
 * আমাদের এই কমন ইমেইলওয়ালা অ্যাকাউন্টগুলো মার্চ (Merge) করতে হবে এবং ইমেইলগুলো আলফাবেটিক্যালি সাজিয়ে রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Disjoint Set / Union-Find):
 * ১. প্রথমে প্রতিটি ইমেইলকে একটি ইনডেক্স (0, 1, 2...) দেব, কারণ Union-Find নাম্বারের ওপর ভালো কাজ করে।
 * ২. একই অ্যাকাউন্টের সবগুলো ইমেইলকে Union করে একই সেটে (set) ফেলব।
 * ৩. এরপর প্রতিটি ইমেইলের আল্টিমেট প্যারেন্ট (রুট) খুঁজে বের করে, ইমেইলগুলোকে সেই প্যারেন্টের আন্ডারে একটি ম্যাপে গ্রুপ করব।
 * ৪. সবশেষে গ্রুপ করা ইমেইলগুলো সর্ট করে নামের সাথে যুক্ত করে রেজাল্ট তৈরি করব।
 * 
 * Time Complexity: O(N * K log(N * K)) - যেখানে N হলো অ্যাকাউন্ট সংখ্যা এবং K হলো সর্বোচ্চ ইমেইল সংখ্যা। সর্টিংয়ের কারণে log।
 * Space Complexity: O(N * K)
 */