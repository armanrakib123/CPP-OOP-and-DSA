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
    vector<vector<int>> result;
    
    void findPaths(TreeNode* node, int remainingSum, vector<int>& currentPath) {
        if (node == nullptr) return;
        
        // বর্তমান নোডটি পাথে যোগ করা
        currentPath.push_back(node->val);
        
        // যদি এটি লিফ নোড হয় এবং অবশিষ্ট যোগফল বর্তমান নোডের মানের সমান হয়
        if (node->left == nullptr && node->right == nullptr && remainingSum == node->val) {
            result.push_back(currentPath);
        } else {
            // বাম ও ডান সাব-ট্রিতে খোঁজা
            findPaths(node->left, remainingSum - node->val, currentPath);
            findPaths(node->right, remainingSum - node->val, currentPath);
        }
        
        // ব্যাকট্র্যাকিং: প্যারেন্ট নোডে ফিরে যাওয়ার সময় শেষ এলিমেন্ট পপ করা
        currentPath.pop_back();
    }

public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        result.clear();
        vector<int> currentPath;
        findPaths(root, targetSum, currentPath);
        return result;
    }
};

int main() {
    TreeNode* root = new TreeNode(5);
    root->left = new TreeNode(4);
    root->right = new TreeNode(8);
    root->left->left = new TreeNode(11);
    root->left->left->left = new TreeNode(7);
    root->left->left->right = new TreeNode(2);
    
    Solution sol;
    vector<vector<int>> res = sol.pathSum(root, 22);
    
    cout << "Valid Paths: " << endl;
    for (auto path : res) {
        cout << "[ ";
        for (int x : path) cout << x << " ";
        cout << "]" << endl;
    }
    // Output: [ 5 4 11 2 ]
    return 0;
}


























/*
 * Problem: 113. Path Sum II (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Path Sum I এর মতোই, তবে এখানে কেবল True/False রিটার্ন করলে হবে না। 
 * রুট থেকে লিফ পর্যন্ত যতগুলো ভ্যালিড পথ আছে, সেগুলোর প্রতিটির নোড লিস্ট আমাদের রেজাল্ট হিসেবে সেভ করতে হবে।
 * 
 * Optimal Approach (DFS with Backtracking):
 * ১. আমরা একটি `currentPath` ভেক্টর রাখব যা আমাদের বর্তমান পথটি ধারণ করবে।
 * ২. রুট থেকে শুরু করে প্রতি নোডের ভ্যালু `currentPath` এ পুশ করব এবং `targetSum` থেকে বিয়োগ করব।
 * ৩. যদি কোনো লিফ নোডে পৌঁছাই এবং টার্গেট 0 হয়, তবে `currentPath` টি আমাদের ফাইনাল রেজাল্ট ভেক্টরে পুশ করব।
 * ৪. রিকার্সন শেষে যখন প্যারেন্ট নোডে ব্যাকট্র্যাক (Backtrack) করব, তখন `currentPath` এর শেষ এলিমেন্টটি পপ (pop_back) করে নেব।
 * 
 * Time Complexity: O(N * H) - ওস্ট কেসে প্রতিটি ভ্যালিড পাত কপি করতে O(N) সময় লাগতে পারে।
 * Space Complexity: O(N) - আউটপুট এবং ব্যাকট্র্যাকিং স্ট্যাকের জন্য।
 */