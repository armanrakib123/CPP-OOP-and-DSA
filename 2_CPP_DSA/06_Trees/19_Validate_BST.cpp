#include <iostream>
#include <climits>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    bool validate(TreeNode* node, long long minVal, long long maxVal) {
        if (node == nullptr) return true;
        
        // রেঞ্জ অতিক্রম করলে
        if (node->val <= minVal || node->val >= maxVal) {
            return false;
        }
        
        // বাম ও ডান সাব-ট্রি রেঞ্জ মডিফাই করে চেক করা
        return validate(node->left, minVal, node->val) 
            && validate(node->right, node->val, maxVal);
    }

public:
    bool isValidBST(TreeNode* root) {
        // শুরুতে লং লং মিনিমাম ও ম্যাক্সিমাম পাস করছি যাতে ইন্টিজার ওভারফ্লো না হয়
        return validate(root, LLONG_MIN, LLONG_MAX);
    }
};

int main() {
    TreeNode* root = new TreeNode(2);
    root->left = new TreeNode(1);
    root->right = new TreeNode(3);
    
    Solution sol;
    cout << "Is Valid BST? " << (sol.isValidBST(root) ? "Yes" : "No") << endl; // Output: Yes
    return 0;
}























/*
 * Problem: 98. Validate Binary Search Tree (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রি BST (Binary Search Tree) কিনা তা চেক করতে হবে।
 * BST এর শর্ত হলো:
 * ১. কোনো নোডের বাম সাব-ট্রির সকল নোডের মান ওই নোডের চেয়ে ছোট হতে হবে।
 * ২. ডান সাব-ট্রির সকল নোডের মান ওই নোডের চেয়ে বড় হতে হবে।
 * 
 * Common Mistake: শুধু `root->left->val < root->val < root->right->val` চেক করলে হবে না। 
 * পুরো সাব-ট্রির সকল নোডকে রেঞ্জের (Range) মধ্যে থাকতে হবে।
 * 
 * Optimal Approach (Range Checking with DFS):
 * আমরা প্রতিটি নোডের জন্য একটি ভ্যালিড মিনিমাম (min) এবং ম্যাক্সিমাম (max) রেঞ্জ পাস করব।
 * - বাম দিকে যাওয়ার সময় ম্যাক্সিমাম রেঞ্জ আপডেট হবে (`maxVal = root->val`)।
 * - ডান দিকে যাওয়ার সময় মিনিমাম রেঞ্জ আপডেট হবে (`minVal = root->val`)।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */