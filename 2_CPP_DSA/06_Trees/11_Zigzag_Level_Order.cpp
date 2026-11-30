#include <iostream>
#include <vector>
#include <queue>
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
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> result;
        if (root == nullptr) return result;
        
        queue<TreeNode*> q;
        q.push(root);
        bool leftToRight = true; // প্রথম লেভেল বাম থেকে ডানে
        
        while (!q.empty()) {
            int levelSize = q.size();
            vector<int> currentLevel(levelSize);
            
            for (int i = 0; i < levelSize; i++) {
                TreeNode* node = q.front();
                q.pop();
                
                // ডিরেকশন অনুযায়ী পজিশন নির্ধারণ
                int index = leftToRight ? i : (levelSize - 1 - i);
                currentLevel[index] = node->val;
                
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            
            // ডিরেকশন ফ্লিপ করা
            leftToRight = !leftToRight;
            result.push_back(currentLevel);
        }
        
        return result;
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    
    Solution sol;
    vector<vector<int>> res = sol.zigzagLevelOrder(root);
    
    cout << "Zigzag Level Order: " << endl;
    for (auto level : res) {
        cout << "[ ";
        for (int x : level) cout << x << " ";
        cout << "]" << endl;
    }
    // Output:
    // [ 3 ]
    // [ 20 9 ]
    // [ 15 7 ]
    return 0;
}























/*
 * Problem: 103. Binary Tree Zigzag Level Order Traversal (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ট্রির নোডগুলোকে লেভেল অর্ডারেই ট্রাভার্স করতে হবে, কিন্তু এক লেভেলে বাম থেকে ডানে গেলে তার পরবর্তী লেভেলে ডান থেকে বামে যেতে হবে (জিগজ্যাগ ফ্যাশনে)।
 * 
 * Optimal Approach (BFS with direction flag):
 * আমরা BFS Level Order Traversal  ব্যবহার করব।
 * প্রতিটি লেভেলের নোড প্রসেস করার সময় একটি বুলিয়ান ফ্ল্যাগ `leftToRight` মেইনটেইন করব।
 * - যদি `leftToRight` সত্য (true) হয়, তবে স্বাভাবিক ক্রমানুসারে সেভ করব।
 * - যদি মিথ্যা (false) হয়, তবে ওই লেভেলের ভেক্টরটিকে রিভার্স (reverse) করে দেব অথবা ইনসার্ট করার সময় বিপরীত দিক থেকে ইনসার্ট করব।
 * প্রতি লেভেল শেষে `leftToRight = !leftToRight` করে ফ্লিপ করে দেব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */