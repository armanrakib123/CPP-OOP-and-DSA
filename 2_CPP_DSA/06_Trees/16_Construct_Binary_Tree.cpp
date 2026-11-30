#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    int preorderIndex;
    unordered_map<int, int> inorderMap;
    
    TreeNode* buildTreeHelper(const vector<int>& preorder, int left, int right) {
        // সীমানা অতিক্রম করলে
        if (left > right) return nullptr;
        
        int rootVal = preorder[preorderIndex++];
        TreeNode* root = new TreeNode(rootVal);
        
        // ইনঅর্ডারে রুটের ইনডেক্স বের করা
        int inorderIndex = inorderMap[rootVal];
        
        // প্রথমে বাম চাইল্ড তৈরি করা, তারপর ডান চাইল্ড (প্রিঅর্ডারের সিকোয়েন্স অনুযায়ী)
        root->left = buildTreeHelper(preorder, left, inorderIndex - 1);
        root->right = buildTreeHelper(preorder, inorderIndex + 1, right);
        
        return root;
    }

public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        preorderIndex = 0;
        inorderMap.clear();
        
        // ইনঅর্ডারের ইনডেক্সগুলো ম্যাপ করা
        for (int i = 0; i < inorder.size(); i++) {
            inorderMap[inorder[i]] = i;
        }
        
        return buildTreeHelper(preorder, 0, inorder.size() - 1);
    }
};

int main() {
    vector<int> preorder = {3, 9, 20, 15, 7};
    vector<int> inorder = {9, 3, 15, 20, 7};
    
    Solution sol;
    TreeNode* root = sol.buildTree(preorder, inorder);
    cout << "Root Val: " << root->val << endl;           // Output: 3
    cout << "Root Left Val: " << root->left->val << endl; // Output: 9
    return 0;
}





















/*
 * Problem: 105. Construct Binary Tree from Preorder and Inorder Traversal (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ট্রির Preorder এবং Inorder ট্রাভার্সাল দেওয়া আছে, আমাদের মূল ট্রিটি পুনর্গঠন (construct) করতে হবে।
 * - Preorder এর প্রথম নোডটি সবসময় ট্রির রুট (Root)। (Root -> Left -> Right)
 * - Inorder এ রুট নোডের বাম পাশের অংশটি বাম সাব-ট্রি এবং ডান পাশের অংশটি ডান সাব-ট্রি তৈরি করে। (Left -> Root -> Right)
 * 
 * Optimal Approach (HashMap + Divide & Conquer):
 * ১. ইনঅর্ডারের নোডগুলোর ইনডেক্স দ্রুত খুঁজতে একটি HashMap তৈরি করব।
 * ২. প্রিঅর্ডারের প্রথম নোডটি রুট হিসেবে নেব।
 * ৩. ইনঅর্ডারে ওই রুটের পজিশন দিয়ে সীমানা (left, right) নির্ধারণ করে বাম ও ডান সাব-ট্রি তৈরি করতে রিকার্সিভ কল করব।
 * 
 * Time Complexity: O(N) - হ্যাশম্যাপ ব্যবহারের ফলে ইনঅর্ডারে রুট খোঁজা O(1) এ হয়।
 * Space Complexity: O(N) - হ্যাশম্যাপ এবং রিকার্সন স্ট্যাকের জন্য।
 */