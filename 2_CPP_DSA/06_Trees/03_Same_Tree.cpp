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
    bool isSameTree(TreeNode* p, TreeNode* q) {
        // দুটি নোডই যদি খালি হয়, তবে তারা সমান
        if (p == nullptr && q == nullptr) return true;
        
        // একটি খালি কিন্তু অন্যটি না হলে তারা সমান নয়
        if (p == nullptr || q == nullptr) return false;
        
        // মান ভিন্ন হলে তারা সমান নয়
        if (p->val != q->val) return false;
        
        // বাম ও ডান সাব-ট্রিও একই কিনা চেক করা
        return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
    }
};

int main() {
    TreeNode* t1 = new TreeNode(1);
    t1->left = new TreeNode(2);
    t1->right = new TreeNode(3);
    
    TreeNode* t2 = new TreeNode(1);
    t2->left = new TreeNode(2);
    t2->right = new TreeNode(3);
    
    Solution sol;
    cout << "Is Same Tree? " << (sol.isSameTree(t1, t2) ? "Yes" : "No") << endl; // Output: Yes
    return 0;
}




















/*
 * Problem: 100. Same Tree (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি বাইনারি ট্রি একই কি না তা চেক করতে হবে। দুটি ট্রিকে তখনই সমান বলা হবে যদি তাদের স্ট্রাকচার এবং প্রতিটি নোডের মান একই হয়।
 * 
 * Optimal Approach (DFS / Recursion):
 * আমরা দুটি ট্রির নোডগুলোকে একসাথে রিকার্সিভলি কম্পেয়ার করতে পারি।
 * ১. যদি দুটি নোডই NULL হয়, তবে তারা সমান (True)।
 * ২. যদি একটি NULL কিন্তু অন্যটি NULL না হয়, তবে তারা সমান নয় (False)।
 * ৩. যদি দুটি নোডের মান ভিন্ন হয়, তবে তারা সমান নয় (False)।
 * ৪. বাম সাব-ট্রি এবং ডান সাব-ট্রি দুটির জন্যই রিকার্সিভ চেক করব।
 * 
 * Time Complexity: O(N) - যেখানে N হলো ট্রির মোট নোড সংখ্যা।
 * Space Complexity: O(H) - রিকার্শন কল স্ট্যাকের জন্য।
 */