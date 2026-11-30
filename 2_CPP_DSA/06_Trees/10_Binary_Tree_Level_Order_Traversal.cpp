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
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> result;
        if (root == nullptr) return result;
        
        queue<TreeNode*> q;
        q.push(root);
        
        while (!q.empty()) {
            int levelSize = q.size();
            vector<int> currentLevel;
            
            for (int i = 0; i < levelSize; i++) {
                TreeNode* node = q.front();
                q.pop();
                
                currentLevel.push_back(node->val);
                
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            
            result.push_back(currentLevel);
        }
        
        return result;
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    
    Solution sol;
    vector<vector<int>> res = sol.levelOrder(root);
    
    cout << "Level Order: " << endl;
    for (auto level : res) {
        cout << "[ ";
        for (int x : level) cout << x << " ";
        cout << "]" << endl;
    }
    // Output:
    // [ 3 ]
    // [ 9 20 ]
    return 0;
}

























/*
 * Problem: 102. Binary Tree Level Order Traversal (LeetCode Medium)
 * 
 * Note: যদিও এই প্রবলেমটি Queue মডিউলে করা হয়েছে, কিন্তু Trees মডিউলেও এটি অত্যন্ত মৌলিক এবং গুরুত্বপূর্ণ বিধায় পুনরায় অন্তর্ভুক্ত করা হলো।
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * লেভেল অর্ডার ট্রাভার্সাল বলতে বোঝায় ট্রির প্রতিটি লেভেলের নোডগুলো উপর থেকে নিচে এবং বাম থেকে ডানে এক এক করে ভিজিট করা।
 * 
 * Optimal Approach (BFS using Queue):
 * আমরা Queue দিয়ে লেভেল বাই লেভেল নেভিগেট করব।
 * `levelSize` লক করে প্রতিটি লেভেলের নোড আলাদা ভেক্টরে সেভ করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */