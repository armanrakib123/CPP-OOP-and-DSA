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
private:
    TreeNode* first = nullptr;
    TreeNode* second = nullptr;
    TreeNode* prev = nullptr;
    
    void inorder(TreeNode* root) {
        if (root == nullptr) return;
        
        inorder(root->left);
        
        // যদি BST নিয়ম ভঙ্গ হয়
        if (prev != nullptr && root->val < prev->val) {
            // প্রথমবার নিয়ম ভঙ্গ হলে 'first' নোডটি হবে 'prev'
            if (first == nullptr) {
                first = prev;
            }
            // দ্বিতীয়বার নিয়ম ভঙ্গ হলে 'second' নোডটি হবে বর্তমান 'root'
            second = root;
        }
        prev = root; // বর্তমান নোডটি পরবর্তী ধাপে prev হবে
        
        inorder(root->right);
    }

public:
    void recoverTree(TreeNode* root) {
        first = second = prev = nullptr;
        inorder(root);
        
        // দুটি নোডের ভ্যালু সোয়াপ করা
        if (first != nullptr && second != nullptr) {
            swap(first->val, second->val);
        }
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(3);
    root->left->right = new TreeNode(2); // ভুল BST: ৩ এবং ১ অদলবদল হওয়া উচিত
    
    Solution sol;
    sol.recoverTree(root);
    cout << "Recovered Root Left Val: " << root->left->val << endl; // Output: 2
    return 0;
}






















/*
 * Problem: 99. Recover Binary Search Tree (LeetCode Medium) - **FAANG Hard-ish**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি BST এর ঠিক দুটি নোড ভুল করে অদলবদল (swap) করা হয়েছে। আমাদের সেই দুটি নোড খুঁজে বের করে আবার সঠিক অবস্থানে ফিরিয়ে আনতে হবে।
 * 
 * Optimal Approach (Inorder Traversal with 3 pointers):
 * Inorder Traversal করলে ভ্যালুগুলো সর্টেড থাকবে। 
 * যদি দুটি মান অদলবদল করা হয়, তবে সর্টিং অর্ডারে ঝামেলা হবে।
 * যেমন: সর্টেড অর্ডার [1, 2, 3, 4, 5] এর বদলে যদি ২ ও ৪ সোয়াপ হয়ে [1, 4, 3, 2, 5] হয়।
 * এখানে ঝামেলা দুটি জায়গায়:
 * ১. প্রথম উল্টো মান: ৪ এর পর ৩ (এখানে ৪ হলো প্রথম ভুল নোড `first`)।
 * ২. দ্বিতীয় উল্টো মান: ৩ এর পর ২ (এখানে ২ হলো দ্বিতীয় ভুল নোড `second`)।
 * 
 * আমরা Inorder ট্রাভার্সাল করার সময় ৩টি পয়েন্টার ট্র্যাক করব:
 * - `prev`: পূর্ববর্তী ভিজিট করা নোড।
 * - `first`: প্রথম ভুল নোড।
 * - `second`: দ্বিতীয় ভুল নোড।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H) - রিকার্সন স্ট্যাক।
 */