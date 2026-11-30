#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
public:
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        // x -> y -> values
        map<int, map<int, multiset<int>>> nodes;
        // queue containing {node, {x, y}}
        queue<pair<TreeNode*, pair<int, int>>> q;
        
        q.push({root, {0, 0}});
        
        while (!q.empty()) {
            auto p = q.front();
            q.pop();
            
            TreeNode* temp = p.first;
            int x = p.second.first;
            int y = p.second.second;
            
            nodes[x][y].insert(temp->val);
            
            if (temp->left) {
                q.push({temp->left, {x - 1, y + 1}});
            }
            if (temp->right) {
                q.push({temp->right, {x + 1, y + 1}});
            }
        }
        
        vector<vector<int>> ans;
        for (auto p : nodes) {
            vector<int> col;
            for (auto q : p.second) {
                col.insert(col.end(), q.second.begin(), q.second.end());
            }
            ans.push_back(col);
        }
        return ans;
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    
    Solution sol;
    vector<vector<int>> res = sol.verticalTraversal(root);
    
    cout << "Vertical Traversal: " << endl;
    for (auto col : res) {
        cout << "[ ";
        for (int x : col) cout << x << " ";
        cout << "]" << endl;
    }
    // Output:
    // [ 9 ]
    // [ 3 15 ]
    // [ 20 ]
    // [ 7 ]
    return 0;
}





















/*
 * Problem: 987. Vertical Order Traversal of a Binary Tree (LeetCode Hard) - **FAANG Hard Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ট্রির নোডগুলোকে ভার্টিক্যাল কলাম (Vertical Column) অনুযায়ী উপর থেকে নিচে এবং বাম থেকে ডানে সাজাতে হবে।
 * প্রতিটি নোডকে আমরা একটি স্থানাঙ্ক (x, y) দিয়ে প্রকাশ করতে পারি:
 * - রুটের কোঅর্ডিনেট (0, 0)।
 * - বামে গেলে: (x-1, y+1)
 * - ডানে গেলে: (x+1, y+1)
 * 
 * যদি একই অবস্থানে একাধিক নোড থাকে, তবে তাদের মানের ক্রমানুসারে (sorted order) রাখতে হবে।
 * 
 * Optimal Approach (BFS with Coordinate Mapping):
 * ১. BFS এ প্রতিটি নোডের সাথে তার x এবং y স্থানাঙ্ক কিউতে পুশ করব।
 * ২. একটি নেস্টেড ম্যাপ `map<int, map<int, multiset<int>>> nodes` ব্যবহার করব।
 *    - প্রথম কী: x কোঅর্ডিনেট (বাম থেকে ডান সর্ট করার জন্য)।
 *    - দ্বিতীয় কী: y কোঅর্ডিনেট (উপর থেকে নিচে সর্ট করার জন্য)।
 *    - ভ্যালু: multiset (একই পয়েন্টের একাধিক ভ্যালু সর্ট করার জন্য)।
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */