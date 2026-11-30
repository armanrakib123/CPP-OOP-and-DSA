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
    void flatten(TreeNode* root) {
        TreeNode* curr = root;
        
        while (curr != nullptr) {
            if (curr->left != nullptr) {
                // বাম সাব-ট্রির সবচেয়ে ডানদিকের নোড খোঁজা
                TreeNode* prev = curr->left;
                while (prev->right != nullptr) {
                    prev = prev->right;
                }
                
                // বর্তমান নোডের ডান সাব-ট্রিকে সেখানে যুক্ত করা
                prev->right = curr->right;
                
                // বাম অংশকে ডানে নিয়ে আসা
                curr->right = curr->left;
                curr->left = nullptr; // বাম অংশ খালি করা
            }
            // পরবর্তী ডান নোডে যাওয়া
            curr = curr->right;
        }
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(5);
    root->left->left = new TreeNode(3);
    root->left->right = new TreeNode(4);
    
    Solution sol;
    sol.flatten(root);
    
    // ফ্ল্যাটেনড লিস্ট প্রিন্ট করা
    TreeNode* temp = root;
    while (temp) {
        cout << temp->val << " -> ";
        temp = temp->right;
    }
    cout << "NULL" << endl;
    // Output: 1 -> 2 -> 3 -> 4 -> 5 -> NULL
    return 0;
}

















/*
 * Problem: 114. Flatten Binary Tree to Linked List (LeetCode Medium) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রিকে ইন-প্লেস (In-place) ফ্লাটেন (flatten) করে একটি লিঙ্কড লিস্টের মতো বানাতে হবে 
 * যেখানে শুধুমাত্র `right` পয়েন্টার ব্যবহার হবে এবং নোডগুলো Preorder সিকোয়েন্সে থাকবে।
 * 
 * Optimal Approach (Morris-like O(1) Space):
 * ১. রুট থেকে শুরু করে প্রতি নোডের বাম চাইল্ড চেক করব।
 * ২. যদি বাম চাইল্ড থাকে, তবে বাম সাব-ট্রির সবচেয়ে ডানদিকের নোডটি (Rightmost node of left subtree) খুঁজে বের করব। 
 *    কারণ প্রিঅর্ডার অনুযায়ী, বাম সাব-ট্রির কাজ শেষ হওয়ার পরেই ডান সাব-ট্রি শুরু হয়। 
 *    তাই আমরা বর্তমান নোডের ডান সাব-ট্রিটিকে ওই Rightmost নোডের ডান পাশে কানেক্ট করে দেব।
 * ৩. এরপর বর্তমান নোডের ডান পাশে বাম চাইল্ডটিকে বসাব এবং বাম চাইল্ডটি NULL করে দেব।
 * ৪. এরপর ডান দিকে এক ধাপ এগিয়ে যাব।
 * 
 * Time Complexity: O(N) - প্রতিটি এজ সর্বোচ্চ দুইবার ট্রাভার্স করা হয়।
 * Space Complexity: O(1) - কোনো রিকার্সন বা এক্সট্রা স্পেস ছাড়াই!
 */