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
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        // বেস কেস
        if (root == nullptr || root == p || root == q) {
            return root;
        }
        
        TreeNode* leftLCA = lowestCommonAncestor(root->left, p, q);
        TreeNode* rightLCA = lowestCommonAncestor(root->right, p, q);
        
        // p ও q যদি দুই পাশে বিভক্ত থাকে
        if (leftLCA != nullptr && rightLCA != nullptr) {
            return root;
        }
        
        // যেকোনো এক পাশ থেকে ভ্যালু পাওয়া গেলে
        return leftLCA != nullptr ? leftLCA : rightLCA;
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    TreeNode* p = new TreeNode(5);
    TreeNode* q = new TreeNode(1);
    root->left = p;
    root->right = q;
    p->left = new TreeNode(6);
    p->right = new TreeNode(2);
    
    Solution sol;
    TreeNode* lca = sol.lowestCommonAncestor(root, p, q);
    cout << "LCA of 5 and 1: " << lca->val << endl; // Output: 3
    return 0;
}























/*
 * Problem: 236. Lowest Common Ancestor of a Binary Tree (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বাইনারি ট্রির দুটি নোড p এবং q এর জন্য সর্বনিম্ন সাধারণ পূর্বপুরুষ (Lowest Common Ancestor - LCA) বের করতে হবে।
 * LCA হলো এমন একটি নোড T যার বংশধর (descendants) হিসেবে p এবং q উভয়ই থাকে।
 * 
 * Optimal Approach (DFS / Recursion):
 * ১. বেস কেস: যদি বর্তমান নোডটি NULL হয় অথবা p বা q এর সমান হয়, তবে আমরা সরাসরি বর্তমান নোডটি রিটার্ন করব।
 * ২. রিকার্সিভলি বাম ও ডান সাব-ট্রিতে p এবং q কে খুঁজব।
 * ৩. ফলাফল যাচাই:
 *    - যদি বাম সাব-ট্রি থেকে এবং ডান সাব-ট্রি থেকে ভিন্ন দুটি অশূন্য (non-null) নোড রিটার্ন আসে, 
 *      তার মানে বর্তমান নোডের একপাশে p এবং অন্যপাশে q আছে। তাই বর্তমান নোডটিই LCA!
 *    - যদি যেকোনো এক পাশ থেকে অশূন্য নোড রিটার্ন আসে, তবে সেটিই LCA এর অংশ হতে পারে, তাই ওটিই উপরে পাঠিয়ে দেব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */