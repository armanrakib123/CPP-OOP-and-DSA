#include <iostream>
#include <stack>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        TreeNode* curr = root;
        
        while (curr != nullptr || !st.empty()) {
            // ১. বাম সীমানার শেষ পর্যন্ত যাওয়া
            while (curr != nullptr) {
                st.push(curr);
                curr = curr->left;
            }
            
            // ২. পপ করা এবং কাউন্ট চেক
            curr = st.top();
            st.pop();
            
            k--;
            if (k == 0) {
                return curr->val;
            }
            
            // ৩. ডান সাব-ট্রিতে মুভ করা
            curr = curr->right;
        }
        
        return -1;
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(1);
    root->right = new TreeNode(4);
    root->left->right = new TreeNode(2);
    
    Solution sol;
    cout << "2nd Smallest: " << sol.kthSmallest(root, 2) << endl; // Output: 2
    return 0;
}























/*
 * Problem: 230. Kth Smallest Element in a BST (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * BST এর একটি অন্যতম বিশেষ গুণ হলো এর Inorder Traversal (Left -> Root -> Right) করলে নোডগুলো সবসময় ছোট থেকে বড় (sorted order) ক্রমানুসারে পাওয়া যায়।
 * আমাদের k-তম সবচেয়ে ছোট এলিমেন্টটি বের করতে হবে।
 * 
 * Optimal Approach (Iterative Inorder using Stack):
 * আমরা রিকার্সন ছাড়াও একটি স্ট্যাক ব্যবহার করে ইটারেটিভলি (Iterative) Inorder Traversal করতে পারি।
 * ১. রুট থেকে শুরু করে যতক্ষণ বাম চাইল্ড আছে, সব নোড স্ট্যাকে পুশ করব।
 * ২. এরপর স্ট্যাক থেকে নোড পপ করব, `k` এর মান ১ কমাব।
 * ৩. যখন `k == 0` হবে, পপ করা নোডটিই আমাদের উত্তর।
 * ৪. এরপর বর্তমান নোডের ডান সাব-ট্রিতে যাব।
 * 
 * Time Complexity: O(H + K) - ওস্ট কেসে ট্রির হাইট H এবং K টি নোড ভিজিট করা হয়।
 * Space Complexity: O(H) - স্ট্যাকের জন্য।
 */