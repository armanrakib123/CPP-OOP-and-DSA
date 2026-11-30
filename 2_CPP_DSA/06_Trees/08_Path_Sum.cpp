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
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (root == nullptr) return false;
        
        // যদি এটি লিফ নোড হয় এবং টার্গেট পূরণ হয়
        if (root->left == nullptr && root->right == nullptr) {
            return targetSum == root->val;
        }
        
        // রিকার্সিভলি সাব-ট্রিতে খোঁজা
        return hasPathSum(root->left, targetSum - root->val) 
            || hasPathSum(root->right, targetSum - root->val);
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
    cout << "Has Path Sum 22? " << (sol.hasPathSum(root, 22) ? "Yes" : "No") << endl; // Output: Yes (5 -> 4 -> 11 -> 2)
    return 0;
}


























/*
 * Problem: 112. Path Sum (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রি এবং একটি `targetSum` দেওয়া আছে। রুট থেকে যেকোনো লিফ (leaf) নোড পর্যন্ত এমন কোনো পথ আছে কি না যার নোডগুলোর যোগফল `targetSum` এর সমান হয়।
 * 
 * Optimal Approach (DFS / Recursion):
 * আমরা রুট থেকে নামার সময় `targetSum` থেকে বর্তমান নোডের মান বিয়োগ করে করে এগোব।
 * ১. যদি নোড NULL হয়, রিটার্ন False।
 * ২. যদি এটি লিফ নোড হয় এবং `targetSum` বর্তমান নোডের মানের সমান হয়, তবে True রিটার্ন করব।
 * ৩. বাম অথবা ডান যেকোনো সাব-ট্রির মধ্য দিয়ে পথটি পাওয়া গেলে True হবে।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */