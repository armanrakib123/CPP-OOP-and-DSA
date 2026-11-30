#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        if (root == nullptr) {
            return new TreeNode(val);
        }
        
        if (val < root->val) {
            root->left = insertIntoBST(root->left, val);
        } else {
            root->right = insertIntoBST(root->right, val);
        }
        
        return root;
    }
};

int main() {
    TreeNode* root = new TreeNode(4);
    root->left = new TreeNode(2);
    root->right = new TreeNode(7);
    
    Solution sol;
    TreeNode* newRoot = sol.insertIntoBST(root, 5);
    cout << "Root Right Left Val: " << newRoot->right->left->val << endl; // Output: 5
    return 0;
}





















/*
 * Problem: 701. Insert into a Binary Search Tree (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * BST তে একটি নতুন মান ইনসার্ট করতে হবে। ইনসার্ট করার পর যেন BST প্রপার্টি নষ্ট না হয়।
 * 
 * Optimal Approach (DFS / Recursion):
 * ১. যদি বর্তমান নোডটি NULL হয়, তবে এটিই নতুন নোডের পারফেক্ট পজিশন। আমরা নতুন নোড তৈরি করে রিটার্ন করব।
 * ২. যদি `val < root->val`, বাম সাব-ট্রিতে রিকার্সিভলি ইনসার্ট করব।
 * ৩. যদি `val > root->val`, ডান সাব-ট্রিতে রিকার্সিভলি ইনসার্ট করব।
 * 
 * Time Complexity: O(H)
 * Space Complexity: O(H)
 */