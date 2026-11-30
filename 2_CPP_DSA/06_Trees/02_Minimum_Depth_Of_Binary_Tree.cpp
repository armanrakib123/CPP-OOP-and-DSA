#include <iostream>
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
    int minDepth(TreeNode* root) {
        if (root == nullptr) return 0;
        
        // যদি এটি লিফ নোড হয়
        if (root->left == nullptr && root->right == nullptr) {
            return 1;
        }
        
        // যদি বাম চাইল্ড খালি থাকে, তবে কেবল ডানদিকেরটা চেক করতে হবে
        if (root->left == nullptr) {
            return minDepth(root->right) + 1;
        }
        
        // যদি ডান চাইল্ড খালি থাকে, তবে কেবল বামদিকেরটা চেক করতে হবে
        if (root->right == nullptr) {
            return minDepth(root->left) + 1;
        }
        
        // দুটির কোনোটিই খালি না থাকলে দুটির মিনিমাম নেওয়া
        return min(minDepth(root->left), minDepth(root->right)) + 1;
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    
    Solution sol;
    cout << "Min Depth: " << sol.minDepth(root) << endl; // Output: 2 (root -> 9)
    return 0;
}
























/*
 * Problem: 111. Minimum Depth of Binary Tree (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * রুট নোড থেকে শুরু করে সবচেয়ে কাছের লিফ (leaf) নোড পর্যন্ত পথের নোড সংখ্যাই হলো মিনিমাম ডেপথ। 
 * লিফ নোড মানে হলো এমন নোড যার কোনো বাম বা ডান চাইল্ড নেই।
 * 
 * Optimal Approach (DFS / Recursion with Edge Cases):
 * সাধারণ `min(left, right) + 1` করলে হবে না। কারণ কোনো নোডের যদি একটি চাইল্ড না থাকে, তবে সেটি লিফ নোড নয়। 
 * যেমন: রুট নোডের শুধু ডান চাইল্ড আছে, বাম চাইল্ড NULL। এখানে মিনিমাম ডেপথ ১ হবে না, কারণ রুটের কোনো বাম চাইল্ড নেই কিন্তু ডান পাশে আরও নোড আছে।
 * 
 * রুলস:
 * ১. যদি root NULL হয়, রিটার্ন 0।
 * ২. যদি বাম চাইল্ড NULL হয়, তবে শুধু ডান সাব-ট্রির মিনিমাম ডেপথ বের করব। (`minDepth(root->right) + 1`)
 * ৩. যদি ডান চাইল্ড NULL হয়, তবে শুধু বাম সাব-ট্রির মিনিমাম ডেপথ বের করব। (`minDepth(root->left) + 1`)
 * ৪. যদি দুটির কোনোটিই NULL না হয়, তবে `min(left, right) + 1` রিটার্ন করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */