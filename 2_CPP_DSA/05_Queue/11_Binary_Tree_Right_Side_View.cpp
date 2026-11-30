#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> result;
        if (root == nullptr) return result;
        
        queue<TreeNode*> q;
        q.push(root);
        
        while (!q.empty()) {
            int levelSize = q.size();
            
            for (int i = 0; i < levelSize; i++) {
                TreeNode* node = q.front();
                q.pop();
                
                // যদি এটি বর্তমান লেভেলের একদম শেষ (ডানদিকের) নোড হয়
                if (i == levelSize - 1) {
                    result.push_back(node->val);
                }
                
                // বাম থেকে ডানে চাইল্ড পুশ করা
                if (node->left != nullptr) q.push(node->left);
                if (node->right != nullptr) q.push(node->right);
            }
        }
        
        return result;
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->right = new TreeNode(5);
    root->right->right = new TreeNode(4);
    
    Solution sol;
    vector<int> res = sol.rightSideView(root);
    
    cout << "Right Side View: ";
    for(int val : res) cout << val << " "; 
    // Output: 1 3 4
    
    return 0;
}





























/*
 * Problem: 199. Binary Tree Right Side View (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনি যদি একটি বাইনারি ট্রির ডান দিক থেকে তাকান, তবে যে নোডগুলো দেখতে পাবেন সেগুলোই হলো রাইট সাইড ভিউ।
 * সহজ ভাষায়, ট্রির প্রতিটি লেভেলের একদম শেষের (ডানদিকের) নোডটি আমাদের লাগবে।
 * 
 * Optimal Approach (BFS using Queue):
 * আমরা Level Order Traversal (BFS) ব্যবহার করব।
 * প্রতিটি লেভেলের সব নোড Queue থেকে পপ করার সময়, আমরা শুধু লক্ষ্য রাখব যে কোনটি ওই লেভেলের শেষ নোড।
 * লেভেলের শেষ নোডটি (যখন `i == levelSize - 1`) আমরা রেজাল্ট ভেক্টরে সেভ করব।
 * 
 * Time Complexity: O(N) - প্রতিটি নোড একবার ট্রাভার্স করা হয়।
 * Space Complexity: O(N) - Queue এর জন্য।
 */