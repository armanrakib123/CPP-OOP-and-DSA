#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    int sum = 0;

public:
    TreeNode* convertBST(TreeNode* root) {
        if (root != nullptr) {
            // ১. ডান সাব-ট্রিতে যাওয়া
            convertBST(root->right);
            
            // ২. নিজের কাজ করা (রানিং যোগফল দিয়ে আপডেট করা)
            sum += root->val;
            root->val = sum;
            
            // ৩. বাম সাব-ট্রিতে যাওয়া
            convertBST(root->left);
        }
        return root;
    }
};

int main() {
    TreeNode* root = new TreeNode(4);
    root->left = new TreeNode(1);
    root->right = new TreeNode(6);
    
    Solution sol;
    TreeNode* newRoot = sol.convertBST(root);
    cout << "New Root Val (4+6): " << newRoot->val << endl; // Output: 10
    return 0;
}

























/*
 * Problem: 538 / 1038. Convert BST to Greater Tree (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * BST এর প্রতিটি নোডের মান এমনভাবে পরিবর্তন করতে হবে যেন তা বর্তমান নোডের চেয়ে বড় বা সমান মূল BST এর সকল নোডের মানের যোগফলের সমান হয়।
 * 
 * Optimal Approach (Reverse Inorder Traversal):
 * আমরা জানি Inorder Traversal এ ছোট থেকে বড় ক্রমানুসারে অ্যাক্সেস করা হয়।
 * কিন্তু আমরা যদি এটি উল্টো করি, অর্থাৎ ডান থেকে বামে যাই (Right -> Root -> Left), 
 * তবে আমরা বড় থেকে ছোট ক্রমানুসারে নোডগুলো ভিজিট করতে পারব।
 * আমরা একটি রানিং যোগফল `sum` মেইনটেইন করব। 
 * প্রতিটি নোডে যাওয়ার পর:
 * ১. `sum` এর সাথে বর্তমান নোডের মান যোগ করব।
 * ২. নোডের মান আপডেট করে `sum` এর সমান করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */