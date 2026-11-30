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
    int diameter;
    
    int calculateHeight(TreeNode* node) {
        if (node == nullptr) return 0;
        
        int leftHeight = calculateHeight(node->left);
        int rightHeight = calculateHeight(node->right);
        
        // বর্তমান নোডকে টার্নিং পয়েন্ট ধরে ডায়ামিটার আপডেট করা
        diameter = max(diameter, leftHeight + rightHeight);
        
        // প্যারেন্ট নোডের জন্য উচ্চতা রিটার্ন করা
        return max(leftHeight, rightHeight) + 1;
    }

public:
    int diameterOfBinaryTree(TreeNode* root) {
        diameter = 0;
        calculateHeight(root);
        return diameter;
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    
    Solution sol;
    cout << "Diameter: " << sol.diameterOfBinaryTree(root) << endl; // Output: 3 (Path: 4 -> 2 -> 1 -> 3 or 5 -> 2 -> 1 -> 3)
    return 0;
}






















/*
 * Problem: 543. Diameter of Binary Tree (LeetCode Easy) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বাইনারি ট্রির ডায়ামিটার হলো ট্রির যেকোনো দুটি নোডের মধ্যকার দীর্ঘতম পথের দৈর্ঘ্য (edges এর সংখ্যা)। এই পথটি রুট নোড দিয়ে যেতেও পারে, আবার নাও যেতে পারে।
 * 
 * Optimal Approach (DFS - Bottom-Up):
 * যেকোনো একটি নোডকে টার্নিং পয়েন্ট বা সর্বোচ্চ বাঁক হিসেবে ধরে পথের দৈর্ঘ্য হবে: `বাম_সাব-ট্রির_উচ্চতা + ডান_সাব-ট্রির_উচ্চতা`।
 * আমরা Bottom-Up হাইট ক্যালকুলেশন করব এবং গ্লোবাল একটি ভ্যারিয়েবলে ডায়ামিটার ট্র্যাক করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */