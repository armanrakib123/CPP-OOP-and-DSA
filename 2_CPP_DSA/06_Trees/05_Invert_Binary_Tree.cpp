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
    TreeNode* invertTree(TreeNode* root) {
        if (root == nullptr) return nullptr;
        
        // রিকার্সিভলি ইনভার্ট করা
        TreeNode* invertedLeft = invertTree(root->left);
        TreeNode* invertedRight = invertTree(root->right);
        
        // সোয়াপিং করা
        root->left = invertedRight;
        root->right = invertedLeft;
        
        return root;
    }
};

int main() {
    TreeNode* root = new TreeNode(4);
    root->left = new TreeNode(2);
    root->right = new TreeNode(7);
    
    Solution sol;
    TreeNode* inverted = sol.invertTree(root);
    
    cout << "Inverted Root Left: " << inverted->left->val << endl;   // Output: 7
    cout << "Inverted Root Right: " << inverted->right->val << endl; // Output: 2
    return 0;
}




















/*
 * Problem: 226. Invert Binary Tree (LeetCode Easy) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রির সব নোডের বাম এবং ডান চাইল্ড সোয়াপ (swap) করতে হবে। একে ট্রির মিরর ইমেজ তৈরি করাও বলে।
 * 
 * Optimal Approach (DFS / Recursion):
 * ১. বেস কেস: রুট NULL হলে NULL রিটার্ন করব।
 * ২. রিকার্সিভলি বাম সাব-ট্রি এবং ডান সাব-ট্রি ইনভার্ট করে নেব।
 * ৩. এরপর বর্তমান নোডের বাম ও ডান চাইল্ড অদলবদল (swap) করে দেব।
 * 
 * Time Complexity: O(N) - প্রতিটি নোড একবার প্রসেস করা হয়।
 * Space Complexity: O(H) - কল স্ট্যাকের জন্য।
 */