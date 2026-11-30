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
    int maxDepth(TreeNode* root) {
        // বেস কেস: যদি রুট খালি হয়, তবে গভীরতা ০
        if (root == nullptr) {
            return 0;
        }
        
        // বাম ও ডান সাব-ট্রির গভীরতা আলাদাভাবে বের করা
        int leftDepth = maxDepth(root->left);
        int rightDepth = maxDepth(root->right);
        
        // দুটির মধ্যে যেটি বড়, তার সাথে ১ যোগ করে রিটার্ন করা
        return max(leftDepth, rightDepth) + 1;
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    
    Solution sol;
    cout << "Max Depth: " << sol.maxDepth(root) << endl; // Output: 3
    return 0;
}























/*
 * Problem: 104. Maximum Depth of Binary Tree (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রির সর্বোচ্চ গভীরতা (Maximum Depth) হলো রুট নোড থেকে শুরু করে সবচেয়ে দূরের লিফ (leaf) নোড পর্যন্ত পথের নোড সংখ্যা।
 * 
 * Optimal Approach (DFS / Recursion):
 * আমরা রিকার্সিভলি (Recursively) প্রতিটি সাব-ট্রির গভীরতা বের করতে পারি।
 * ১. বেস কেস: যদি কোনো নোড NULL হয়, তবে তার গভীরতা 0।
 * ২. রিকার্সিভ কল: বাম সাব-ট্রির সর্বোচ্চ গভীরতা (`leftDepth`) এবং ডান সাব-ট্রির সর্বোচ্চ গভীরতা (`rightDepth`) বের করব।
 * ৩. টোটাল ডেপথ: বর্তমান নোডকে যুক্ত করে রেজাল্ট হবে `max(leftDepth, rightDepth) + 1`।
 * 
 * Time Complexity: O(N) - ট্রির প্রতিটি নোড একবার করে ভিজিট করা হয়।
 * Space Complexity: O(H) - রিকার্শন স্ট্যাকের জন্য, যেখানে H হলো ট্রির উচ্চতা (Height)। ওয়ান-সাইডেড ট্রির জন্য ওস্ট কেসে O(N)।
 */