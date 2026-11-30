#include <iostream>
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
    int findBottomLeftValue(TreeNode* root) {
        queue<TreeNode*> q;
        q.push(root);
        TreeNode* node = nullptr;
        
        while (!q.empty()) {
            node = q.front();
            q.pop();
            
            // প্রথমে ডান চাইল্ড পুশ করা
            if (node->right) q.push(node->right);
            // এরপর বাম চাইল্ড পুশ করা
            if (node->left) q.push(node->left);
        }
        
        return node->val; // সর্বশেষ নোডের মান
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->right->left = new TreeNode(5);
    root->right->left->left = new TreeNode(7);
    
    Solution sol;
    cout << "Bottom Left Value: " << sol.findBottomLeftValue(root) << endl; // Output: 7
    return 0;
}






















/*
 * Problem: 513. Find Bottom Left Tree Value (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ট্রির একদম শেষ লেভেলের (bottom-most) সবচেয়ে বামের (left-most) নোডের মান খুঁজে বের করতে হবে।
 * 
 * Optimal Approach (Right-to-Left BFS):
 * সাধারণত BFS এ আমরা বাম থেকে ডানে নোডগুলো কিউতে পুশ করি। 
 * কিন্তু আমরা যদি ডান থেকে বামে (Right-to-Left) নোড পুশ করি, তবে কিউয়ের একদম শেষে যে নোডটি বেঁচে থাকবে, 
 * সেটিই হবে ট্রির সবচেয়ে নিচের সবচেয়ে বামের নোড!
 * ১. রুট নোড কিউতে পুশ করব।
 * ২. লুপের ভেতরে প্রথমে ডান চাইল্ড এবং পরে বাম চাইল্ড কিউতে পুশ করব।
 * ৩. এভাবে লুপ শেষ হলে সর্বশেষ পপ করা নোডটিই আমাদের উত্তর।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */