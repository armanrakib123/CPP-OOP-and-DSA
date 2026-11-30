#include <iostream>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> inorder;
        TreeNode* curr = root;
        
        while (curr != nullptr) {
            if (curr->left == nullptr) {
                inorder.push_back(curr->val);
                curr = curr->right;
            } else {
                // Predecessor খুঁজে বের করা
                TreeNode* prev = curr->left;
                while (prev->right != nullptr && prev->right != curr) {
                    prev = prev->right;
                }
                
                if (prev->right == nullptr) {
                    prev->right = curr; // লিঙ্ক তৈরি করা
                    curr = curr->left;
                } else {
                    prev->right = nullptr; // লিঙ্ক ভেঙে ফেলা
                    inorder.push_back(curr->val);
                    curr = curr->right;
                }
            }
        }
        
        return inorder;
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->right = new TreeNode(2);
    root->right->left = new TreeNode(3);
    
    Solution sol;
    vector<int> res = sol.inorderTraversal(root);
    cout << "Morris Inorder: ";
    for (int x : res) cout << x << " "; // Output: 1 3 2
    cout << endl;
    return 0;
}






















/*
 * Problem: Inorder Traversal using Morris Traversal (LeetCode Medium) - **FAANG Advance Mastery**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * সাধারণত Inorder Traversal করতে রিকার্সন বা স্ট্যাক ব্যবহার করা হয় যার স্পেস কমপ্লেক্সিটি O(H)।
 * Morris Traversal হলো এমন একটি অ্যাডভান্সড মেথড যার মাধ্যমে O(1) অতিরিক্ত মেমরিতে ট্রাভার্সাল করা সম্ভব।
 * এটি মূলত "Threaded Binary Tree" এর ধারণা ব্যবহার করে কাজ করে।
 * 
 * Algorithm:
 * ১. বর্তমান নোড `curr` যদি রুট হয়:
 * ২. যদি `curr->left` খালি (NULL) হয়, তবে `curr` এর মান সেভ করব এবং ডানে যাব (`curr = curr->right`)।
 * ৩. যদি `curr->left` খালি না থাকে, তবে বাম সাব-ট্রির সবচেয়ে ডানদিকের নোডটি (Predecessor) খুঁজে বের করব।
 *    - যদি Predecessor এর ডান পয়েন্টার NULL হয়, তবে এটিকে `curr` এর সাথে লিঙ্ক (Thread/Link) করব এবং বামে যাব (`curr = curr->left`)।
 *    - যদি Predecessor এর ডান পয়েন্টার ইতিমধ্যে `curr` কে নির্দেশ করে, তার মানে বাম দিক ঘোরা শেষ। লিঙ্কটি ভেঙে NULL করে দেব, `curr` এর মান প্রিন্ট করব এবং ডানে যাব (`curr = curr->right`)।
 * 
 * Time Complexity: O(N) - প্রতিটি এজ সর্বোচ্চ ৩ বার ট্রাভার্স করা হয়।
 * Space Complexity: O(1) - একদম কোনো অতিরিক্ত স্পেস ছাড়াই!
 */