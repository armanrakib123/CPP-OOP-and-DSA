#include <iostream>
#include <algorithm>
#include <climits>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    int maxSum;
    
    int maxGain(TreeNode* node) {
        if (node == nullptr) return 0;
        
        // সাব-ট্রি থেকে আসা নেগেটিভ গেইন বাদ দিয়ে 0 ধরা
        int leftGain = max(maxGain(node->left), 0);
        int rightGain = max(maxGain(node->right), 0);
        
        // বর্তমান নোডকে রুট বা টার্নিং পয়েন্ট ধরে নতুন পাথ চেক করা
        int currentPathSum = node->val + leftGain + rightGain;
        maxSum = max(maxSum, currentPathSum);
        
        // উপরে প্যারেন্টের কাছে কেবল এক পাশের সর্বোচ্চ গেইন পাঠানো
        return node->val + max(leftGain, rightGain);
    }

public:
    int maxPathSum(TreeNode* root) {
        maxSum = INT_MIN;
        maxGain(root);
        return maxSum;
    }
};

int main() {
    TreeNode* root = new TreeNode(-10);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    
    Solution sol;
    cout << "Max Path Sum: " << sol.maxPathSum(root) << endl; // Output: 42 (Path: 15 -> 20 -> 7)
    return 0;
}


















/*
 * Problem: 124. Binary Tree Maximum Path Sum (LeetCode Hard) - **FAANG Hard Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ট্রির যেকোনো নোড থেকে শুরু করে অন্য যেকোনো নোড পর্যন্ত একটি পথ (path) চিন্তা করতে হবে যেখানে কোনো নোড একাধিকবার আসবে না।
 * আমাদের এমন পথ খুঁজে বের করতে হবে যার নোডগুলোর যোগফল সর্বোচ্চ (Maximum Path Sum) হয়।
 * 
 * Optimal Approach (DFS - Bottom-Up):
 * প্রতিটি নোডে দাঁড়িয়ে দুটি সিদ্ধান্ত নিতে হবে:
 * ১. এই নোডটিকে টার্নিং পয়েন্ট (শীর্ষ নোড) ধরে বাম ও ডান সাব-ট্রির সর্বোচ্চ যোগফল একসাথে যুক্ত করে একটি পূর্ণ পথ তৈরি করব। 
 *    যোগফল = `node->val + leftMax + rightMax`
 * ২. প্যারেন্ট নোডের সাথে যুক্ত হওয়ার জন্য এই নোডের মধ্য দিয়ে কেবল যেকোনো এক পাশের সর্বোচ্চ পথটি পাঠাব। 
 *    রিটার্ন ভ্যালু = `node->val + max(leftMax, rightMax)`
 * 
 * নেগেটিভ ভ্যালুর ক্ষেত্রে: কোনো সাব-ট্রির যোগফল যদি নেগেটিভ হয়, তবে সেটি আমরা অগ্রাহ্য করব (অর্থাৎ 0 ধরব)।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H)
 */