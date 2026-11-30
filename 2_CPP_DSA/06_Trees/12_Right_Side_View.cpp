#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    void dfs(TreeNode* node, int depth, vector<int>& result) {
        if (node == nullptr) return;
        
        // যদি এই লেভেলে প্রথম নোড হয় (যেহেতু প্রথমে ডানে যাচ্ছি, তাই এটিই ডানদিকের নোড)
        if (depth == result.size()) {
            result.push_back(node->val);
        }
        
        // প্রথমে ডান চাইল্ডে যাওয়া
        dfs(node->right, depth + 1, result);
        // তারপর বাম চাইল্ডে যাওয়া
        dfs(node->left, depth + 1, result);
    }

public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> result;
        dfs(root, 0, result);
        return result;
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->right = new TreeNode(5);
    
    Solution sol;
    vector<int> res = sol.rightSideView(root);
    cout << "Right Side View: ";
    for (int x : res) cout << x << " "; // Output: 1 3 5
    cout << endl;
    return 0;
}

























/*
 * Problem: 199. Binary Tree Right Side View (LeetCode Medium)
 * 
 * Note: এটি Trees মডিউলের জন্য অতি পরিচিত একটি প্রশ্ন বিধায় পুনরায় রাখা হয়েছে।
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ডান দিক থেকে তাকালে ট্রির প্রতি লেভেলের কেবল শেষ নোডটিই দেখা যায়।
 * আমরা BFS/Queue ছাড়াও Recursive DFS দিয়ে এটি চমৎকারভাবে করতে পারি যা ওস্ট কেসে O(H) এক্সট্রা মেমরি নেয়।
 * 
 * Optimal Recursive DFS Approach:
 * আমরা রুট থেকে শুরু করে প্রথমে ডান চাইল্ড এবং পরে বাম চাইল্ড ভিজিট করব (Reverse Preorder Traversal)।
 * প্রতিটি নোডে যাওয়ার সময় যদি দেখি আমাদের বর্তমান গভীরতা (depth) রেজাল্ট ভেক্টরের সাইজের সমান, 
 * তার মানে এই লেভেলে আমরা প্রথমবার কোনো নোড ভিজিট করছি (এবং যেহেতু প্রথমে ডানে যাচ্ছি, এটিই সবচেয়ে ডানদিকের নোড)। 
 * তখন নোডটি রেজাল্টে অ্যাড করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(H) - BFS এর চেয়ে অনেক কম মেমরি লাগে গড়পড়তায়।
 */