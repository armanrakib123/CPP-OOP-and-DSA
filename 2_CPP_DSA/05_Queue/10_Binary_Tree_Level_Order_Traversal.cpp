#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Definition for a binary tree node.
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
            int levelSize = q.size(); // বর্তমান লেভেলের নোড সংখ্যা
            vector<int> currentLevel;
            
            // বর্তমান লেভেলের সব নোড প্রসেস করা
            for (int i = 0; i < levelSize; i++) {
                TreeNode* node = q.front();
                q.pop();
                
                currentLevel.push_back(node->val); // ভ্যালু সেভ করা
                
                // চাইল্ডগুলোকে পরের লেভেলের জন্য কিউতে পুশ করা
                if (node->left != nullptr) {
                    q.push(node->left);
                }
                if (node->right != nullptr) {
                    q.push(node->right);
                }
            }
            
            // বর্তমান লেভেলটি ফাইনাল রেজাল্টে অ্যাড করা
            result.push_back(currentLevel);
        }
        
        return result;
    }
};

// টেস্টিং ফাংশন
int main() {
    // Tree: [3,9,20,null,null,15,7]
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    
    Solution sol;
    vector<vector<int>> result = sol.levelOrder(root);
    
    cout << "Level Order Traversal: " << endl;
    for (auto level : result) {
        cout << "[ ";
        for (int val : level) {
            cout << val << " ";
        }
        cout << "]" << endl;
    }
    // Output:
    // [ 3 ]
    // [ 9 20 ]
    // [ 15 7 ]
    
    return 0;
}



























/*
 * Problem: 102. Binary Tree Level Order Traversal (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রির নোডগুলোকে লেভেল অনুযায়ী (Level by Level) বাম থেকে ডানে ট্রাভার্স করতে হবে। 
 * অর্থাৎ, প্রথম লেভেলে রুট নোড, দ্বিতীয় লেভেলে তার চাইল্ডরা, এভাবে চলবে।
 * 
 * Optimal Approach (BFS using Queue):
 * ট্রি বা গ্রাফের লেভেল অর্ডার ট্রাভার্সাল করার জন্য Breadth-First Search (BFS) ব্যবহার করা হয়।
 * আর BFS এর প্রধান হাতিয়ার হলো Queue।
 * ১. শুরুতে রুট (Root) নোডটিকে Queue তে পুশ করব।
 * ২. একটি while লুপ চালাব যতক্ষণ না Queue খালি হয়।
 * ৩. প্রতি লুপে Queue এর বর্তমান সাইজ বের করে নেব (এটি নির্দেশ করে বর্তমান লেভেলে কতগুলো নোড আছে)।
 * ৪. ওই সাইজ পরিমাণ নোড Queue থেকে পপ করে একটি ভেক্টরে সেভ করব 
 *    এবং তাদের চাইল্ড (left ও right) যদি থাকে, তবে তাদের Queue তে পুশ করব (পরের লেভেলের জন্য)।
 * ৫. সবশেষে ভেক্টরটিকে আমাদের রেজাল্ট ভেক্টরে পুশ করব।
 * 
 * Time Complexity: O(N) - যেখানে N হলো ট্রির মোট নোড সংখ্যা (প্রতিটি নোড একবার কিউতে ঢোকে ও বের হয়)।
 * Space Complexity: O(N) - কিউ এবং রেজাল্ট স্টোর করার জন্য।
 */