#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    int checkHeight(TreeNode* root) {
        if (root == nullptr) return 0;
        
        // বাম পাশের হাইট চেক করা
        int leftHeight = checkHeight(root->left);
        if (leftHeight == -1) return -1; // অলরেডি আনব্যালেন্সড
        
        // ডান পাশের হাইট চেক করা
        int rightHeight = checkHeight(root->right);
        if (rightHeight == -1) return -1; // অলরেডি আনব্যালেন্সড
        
        // যদি উচ্চতার ব্যবধান ১ এর বেশি হয়
        if (abs(leftHeight - rightHeight) > 1) {
            return -1; // আনব্যালেন্সড নির্দেশ করতে -1 রিটার্ন
        }
        
        // ব্যালেন্সড হলে হাইট রিটার্ন করা
        return max(leftHeight, rightHeight) + 1;
    }

public:
    bool isBalanced(TreeNode* root) {
        return checkHeight(root) != -1;
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    
    Solution sol;
    cout << "Is Balanced? " << (sol.isBalanced(root) ? "Yes" : "No") << endl; // Output: Yes
    return 0;
}
























/*
 * Problem: 110. Balanced Binary Tree (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রি তখনই হাইট-ব্যালেন্সড (Height-Balanced) হবে যখন এর প্রতিটি নোডের 
 * বাম এবং ডান সাব-ট্রির উচ্চতার ব্যবধান সর্বোচ্চ ১ হতে পারবে।
 * 
 * Optimal Approach (DFS - Bottom-Up): O(N) Time
 * সাধারণ টপ-ডাউন উপায়ে করলে প্রতি নোডে হাইট বের করতে বারবার রিকার্সন চালানোতে ওস্ট কেসে O(N^2) সময় লাগতে পারে।
 * আমরা bottom-up উপায়ে হাইট বের করার সাথে সাথেই ব্যালেন্সড কিনা চেক করব।
 * - যদি কোনো সাব-ট্রি আনব্যালেন্সড হয়, তবে আমরা হাইট হিসেবে -1 রিটার্ন করে দেব।
 * - যদি ব্যালেন্সড হয়, তবে সাব-ট্রির আসল হাইট রিটার্ন করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */