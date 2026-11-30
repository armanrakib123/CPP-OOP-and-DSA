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
    bool isMirror(TreeNode* p, TreeNode* q) {
        if (p == nullptr && q == nullptr) return true;
        if (p == nullptr || q == nullptr) return false;
        
        // মিরর লজিক: p এর বাম দিকের সাথে q এর ডান দিক তুলনা করা
        return (p->val == q->val) 
            && isMirror(p->left, q->right) 
            && isMirror(p->right, q->left);
    }

public:
    bool isSymmetric(TreeNode* root) {
        if (root == nullptr) return true;
        return isMirror(root->left, root->right);
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(2);
    root->left->left = new TreeNode(3);
    root->left->right = new TreeNode(4);
    root->right->left = new TreeNode(4);
    root->right->right = new TreeNode(3);
    
    Solution sol;
    cout << "Is Symmetric? " << (sol.isSymmetric(root) ? "Yes" : "No") << endl; // Output: Yes
    return 0;
}




















/*
 * Problem: 101. Symmetric Tree (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রি সিমেট্রিক (Symmetric) বা নিজের সাথে মিরর ইমেজ (Mirror Image) কিনা তা চেক করতে হবে।
 * অর্থাৎ বাম পাশের অংশটি যদি ডান পাশের অংশের আয়নায় দেখা ছবি হয়, তবেই এটি সিমেট্রিক।
 * 
 * Optimal Approach (DFS / Recursion with Mirror Logic):
 * আমরা দুটি ভিন্ন ট্রি নয়, বরং রুট নোডের বাম সাব-ট্রি এবং ডান সাব-ট্রিকে মিরর হিসেবে চেক করব।
 * দুটি নোড p এবং q মিরর হবে যদি:
 * ১. তাদের মান সমান হয় (`p->val == q->val`)।
 * ২. p এর বাম চাইল্ড q এর ডান চাইল্ডের মিরর হয় (`p->left` mirror of `q->right`)।
 * ৩. p এর ডান চাইল্ড q এর বাম চাইল্ডের মিরর হয় (`p->right` mirror of `q->left`)।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */