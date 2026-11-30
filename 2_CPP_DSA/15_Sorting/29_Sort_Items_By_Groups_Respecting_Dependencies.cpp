#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
private:
    vector<int> topoSort(vector<vector<int>>& graph, vector<int>& indegree) {
        vector<int> result;
        queue<int> q;
        
        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) q.push(i);
        }
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            result.push_back(u);
            
            for (int v : graph[u]) {
                indegree[v]--;
                if (indegree[v] == 0) q.push(v);
            }
        }
        
        // সাইকেল থাকলে (সব এলিমেন্ট প্রসেস না হলে) খালি রিটার্ন
        return result.size() == indegree.size() ? result : vector<int>();
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // ১. -1 গ্রুপগুলোকে নতুন আইডেন্টিটি দেওয়া
        int groupId = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groupId++;
            }
        }
        
        // ২. গ্রাফ তৈরি
        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);
        
        vector<vector<int>> groupGraph(groupId);
        vector<int> groupIndegree(groupId, 0);
        
        for (int v = 0; v < n; v++) {
            for (int u : beforeItems[v]) {
                // Item Dependency
                itemGraph[u].push_back(v);
                itemIndegree[v]++;
                
                // Group Dependency (যদি তারা আলাদা গ্রুপের হয়)
                if (group[u] != group[v]) {
                    groupGraph[group[u]].push_back(group[v]);
                    groupIndegree[group[v]]++;
                }
            }
        }
        
        // ৩. টপোলজিক্যাল সর্ট
        vector<int> sortedGroups = topoSort(groupGraph, groupIndegree);
        vector<int> sortedItems = topoSort(itemGraph, itemIndegree);
        
        // যদি সাইকেল থাকে
        if (sortedGroups.empty() || sortedItems.empty()) return {};
        
        // ৪. আইটেমগুলোকে তাদের গ্রুপ অনুযায়ী গোছানো
        vector<vector<int>> groupToItems(groupId);
        for (int item : sortedItems) {
            groupToItems[group[item]].push_back(item);
        }
        
        // ৫. চূড়ান্ত রেজাল্ট তৈরি (সর্টেড গ্রুপের অর্ডারে)
        vector<int> result;
        for (int g : sortedGroups) {
            for (int item : groupToItems[g]) {
                result.push_back(item);
            }
        }
        
        return result;
    }
};

int main() {
    int n = 8, m = 2;
    vector<int> group = {-1, -1, 1, 0, 0, 1, 0, -1};
    vector<vector<int>> beforeItems = {{}, {6}, {5}, {6}, {3, 6}, {}, {}, {}};
    
    Solution sol;
    vector<int> res = sol.sortItems(n, m, group, beforeItems);
    
    cout << "Sorted Items Respecting Dependencies:\n";
    for (int item : res) {
        cout << item << " ";
    }
    cout << endl;
    // Output: 6 3 4 1 5 2 0 7 (One valid sorting)
    
    return 0;
}































/*
 * Problem: 1203. Sort Items by Groups Respecting Dependencies (LeetCode Hard) - **FAANG Topological Sort x 2**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু আইটেম `0` থেকে `n-1` পর্যন্ত দেওয়া আছে। প্রতিটি আইটেম কোনো না কোনো গ্রুপের (`group[i]`) অন্তর্ভুক্ত (অথবা -1 যদি কোনো গ্রুপে না থাকে)।
 * কিছু নির্ভরতা (dependencies / beforeItems) দেওয়া আছে, অর্থাৎ কিছু আইটেমকে অবশ্যই অন্য আইটেমের আগে বসাতে হবে।
 * আপনাকে এমনভাবে আইটেমগুলোকে সর্ট করতে হবে যেন:
 * ১. একই গ্রুপের আইটেমগুলো পাশাপাশি থাকে।
 * ২. আইটেমগুলোর ডিপেন্ডেন্সি (beforeItems) ঠিক থাকে।
 * 
 * Optimal Approach (Double Topological Sort):
 * এটি গ্রাফের টপোলজিক্যাল সর্ট (Topological Sort) এর একটি চমৎকার অ্যাপ্লিকেশন।
 * যেহেতু গ্রুপ এবং আইটেম উভয়েরই ডিপেন্ডেন্সি আছে, তাই আমাদের ২ বার টপোলজিক্যাল সর্ট করতে হবে।
 * 
 * ১. আইসোলেটেড আইটেম (group == -1) গুলোকে নতুন গ্রুপ আইডি দেব (যাতে প্রতিটি আইটেম একটি নির্দিষ্ট গ্রুপে থাকে)।
 * ২. আইটেম গ্রাফ এবং গ্রুপ গ্রাফ তৈরি করব:
 *    - আইটেম ডিপেন্ডেন্সি থেকে আইটেম গ্রাফ (Item Graph) এবং In-degree বানাব।
 *    - যদি কোনো আইটেম `u` থেকে `v` তে ডিপেন্ডেন্সি থাকে এবং তারা আলাদা গ্রুপের হয়, 
 *      তবে গ্রুপ `group[u]` থেকে গ্রুপ `group[v]` তে একটি এজ বানাব (Group Graph) এবং In-degree আপডেট করব।
 * ৩. টপোলজিক্যাল সর্ট (Kahn's Algorithm - BFS) চালাব:
 *    - প্রথমে Group Graph সর্ট করব। (এর মাধ্যমে গ্রুপের সঠিক অর্ডার পাব)।
 *    - এরপর Item Graph সর্ট করব। (এর মাধ্যমে সব আইটেমের একটি ভ্যালিড অর্ডার পাব)।
 * ৪. যদি কোনোটিতে সাইকেল (cycle) থাকে (অর্থাৎ সবগুলো এলিমেন্ট সর্ট না হয়), তবে ইম্পসিবল (Return empty)।
 * ৫. যদি সর্ট হয়, তবে আইটেমগুলোকে তাদের গ্রুপের মধ্যে গুছিয়ে নেব (Group to Items mapping)।
 * ৬. সবশেষে সর্টেড গ্রুপের অর্ডার অনুযায়ী রেজাল্ট তৈরি করব।
 * 
 * Time Complexity: O(V + E) - যেখানে V হলো আইটেমের সংখ্যা এবং E হলো ডিপেন্ডেন্সির সংখ্যা।
 * Space Complexity: O(V + E) - গ্রাফ স্টোর করার জন্য।
 */