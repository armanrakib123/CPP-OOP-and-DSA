#include <iostream>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    bool isLeaf(TreeNode* node) {
        return node->left == nullptr && node->right == nullptr;
    }
    
    void addLeftBoundary(TreeNode* root, vector<int>& res) {
        TreeNode* curr = root->left;
        while (curr) {
            if (!isLeaf(curr)) res.push_back(curr->val);
            if (curr->left) curr = curr->left;
            else curr = curr->right;
        }
    }
    
    void addLeaves(TreeNode* root, vector<int>& res) {
        if (root == nullptr) return;
        if (isLeaf(root)) {
            res.push_back(root->val);
            return;
        }
        addLeaves(root->left, res);
        addLeaves(root->right, res);
    }
    
    void addRightBoundary(TreeNode* root, vector<int>& res) {
        TreeNode* curr = root->right;
        vector<int> temp;
        while (curr) {
            if (!isLeaf(curr)) temp.push_back(curr->val);
            if (curr->right) curr = curr->right;
            else curr = curr->left;
        }
        // বিপরীত ক্রমে যুক্ত করা
        for (int i = temp.size() - 1; i >= 0; i--) {
            res.push_back(temp[i]);
        }
    }

public:
    vector<int> boundaryTraversal(TreeNode* root) {
        vector<int> res;
        if (root == nullptr) return res;
        
        if (!isLeaf(root)) {
            res.push_back(root->val);
        }
        
        addLeftBoundary(root, res);
        addLeaves(root, res);
        addRightBoundary(root, res);
        
        return res;
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    
    Solution sol;
    vector<int> res = sol.boundaryTraversal(root);
    cout << "Boundary Traversal: ";
    for (int x : res) cout << x << " "; // Output: 1 2 4 5 3
    cout << endl;
    return 0;
}





















/*
 * Problem: Boundary Traversal of Binary Tree (LeetCode / GeeksforGeeks Medium) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ট্রির বাউন্ডারি নোডগুলো ঘড়ির কাঁটার বিপরীত দিকে (Anti-clockwise) ট্রাভার্স করতে হবে। 
 * বাউন্ডারি ৩টি অংশে বিভক্ত:
 * ১. বাম বাউন্ডারি (Left Boundary - Root এবং Leaves বাদে): রুট থেকে শুরু করে বাম চাইল্ড, না থাকলে ডান চাইল্ড ধরে নামতে হবে।
 * ২. লিফ নোডসমূহ (Leaf Nodes): কেবল বাম ও ডান চাইল্ড বিহীন নোডগুলো প্রিন্ট করতে হবে (ইনঅর্ডার বা প্রিঅর্ডার দিয়ে)।
 * ৩. ডান বাউন্ডারি (Right Boundary - Root এবং Leaves বাদে, বিপরীতক্রমে): রুট থেকে ডান চাইল্ড হয়ে নেমে ট্রাভার্স করে রিভার্স অর্ডারে অ্যাড করতে হবে।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */