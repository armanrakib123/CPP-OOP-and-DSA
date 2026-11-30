#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    TreeNode* findMin(TreeNode* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

public:
    TreeNode* deleteNode(TreeNode* root, int key) {
        if (root == nullptr) return nullptr;
        
        if (key < root->val) {
            root->left = deleteNode(root->left, key);
        } else if (key > root->val) {
            root->right = deleteNode(root->right, key);
        } else {
            // নোডটি পাওয়া গেছে
            
            // কেস ১ এবং কেস ২
            if (root->left == nullptr) {
                TreeNode* temp = root->right;
                delete root;
                return temp;
            } else if (root->right == nullptr) {
                TreeNode* temp = root->left;
                delete root;
                return temp;
            }
            
            // কেস ৩: দুই চাইল্ড থাকলে
            TreeNode* temp = findMin(root->right); // Inorder Successor
            root->val = temp->val;                 // মান পরিবর্তন
            root->right = deleteNode(root->right, temp->val); // Successor নোড ডিলিট
        }
        
        return root;
    }
};

int main() {
    TreeNode* root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(6);
    root->left->left = new TreeNode(2);
    root->left->right = new TreeNode(4);
    
    Solution sol;
    TreeNode* newRoot = sol.deleteNode(root, 3);
    cout << "New Root Left: " << newRoot->left->val << endl; // Output: 4 (or 2)
    return 0;
}

























/*
 * Problem: 450. Delete Node in a BST (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * BST থেকে একটি নির্দিষ্ট মানবিশিষ্ট নোড ডিলিট করতে হবে এবং ডিলিট করার পরও BST এর বৈশিষ্ট্য বজায় রাখতে হবে।
 * 
 * Optimal Approach (DFS / Recursion):
 * ১. প্রথমে নোডটি BST তে খুঁজব।
 *    - যদি `key < root->val`, বাম সাব-ট্রিতে খুঁজব।
 *    - যদি `key > root->val`, ডান সাব-ট্রিতে খুঁজব।
 * ২. নোডটি খুঁজে পাওয়ার পর ৩টি ঘটনা ঘটতে পারে:
 *    - কেস ১ (লিফ নোড): বাম ও ডান চাইল্ড উভয়ই NULL। সরাসরি ডিলিট করে দেব।
 *    - কেস ২ (এক চাইল্ড ওয়ালা নোড): যেকোনো এক চাইল্ড NULL। অন্য চাইল্ডটিকে রুটের পজিশনে বসিয়ে বর্তমান নোড ডিলিট করব।
 *    - কেস ৩ (দুই চাইল্ড ওয়ালা নোড): নোডের দুটি চাইল্ডই আছে। 
 *      ডান সাব-ট্রির সবচেয়ে ছোট নোডটি (Inorder Successor) অথবা বাম সাব-ট্রির সবচেয়ে বড় নোডটি (Inorder Predecessor) খুঁজে বের করব। 
 *      তার মান ডিলিট করা নোডের স্থানে বসিয়ে Successor/Predecessor নোডটি রিকার্সিভলি ডিলিট করে দেব।
 * 
 * Time Complexity: O(H) - ট্রির হাইটের সমান সময় লাগে। ওস্ট কেসে O(N)।
 * Space Complexity: O(H) - রিকার্সন স্ট্যাক।
 */