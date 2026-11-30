#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

class LevelOrderTemplate {
public:
    vector<vector<int>> traverseLevelOrder(TreeNode* root) {
        vector<vector<int>> result;
        if (root == nullptr) return result;
        
        queue<TreeNode*> q;
        q.push(root);
        
        while (!q.empty()) {
            int levelSize = q.size(); // বর্তমান লেভেলে কয়টি নোড আছে তা লক করে নেওয়া
            vector<int> currentLevelNodes;
            
            // ওই সাইজ পর্যন্ত লুপ চালিয়ে শুধুমাত্র এই লেভেলের নোডগুলো প্রসেস করা
            for (int i = 0; i < levelSize; i++) {
                TreeNode* curr = q.front();
                q.pop();
                
                currentLevelNodes.push_back(curr->val);
                
                // পরবর্তী লেভেলের চাইল্ডগুলোকে কিউতে অ্যাড করা
                if (curr->left) q.push(curr->left);
                if (curr->right) q.push(curr->right);
            }
            
            // রেজাল্ট গ্রপ করা
            result.push_back(currentLevelNodes);
        }
        
        return result;
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    
    LevelOrderTemplate lot;
    vector<vector<int>> res = lot.traverseLevelOrder(root);
    
    for (int i = 0; i < res.size(); i++) {
        cout << "Level " << i << ": ";
        for (int val : res[i]) cout << val << " ";
        cout << endl;
    }
    // Output:
    // Level 0: 1
    // Level 1: 2 3
    // Level 2: 4
    
    return 0;
}


















/*
 * Topic: Level Order Traversal Master Template
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বাইনারি ট্রির লেভেল ডিস্ট্যান্স বা প্রতিটি লেভেলের আলাদা হিসাব রাখতে এই টেমপ্লেটটি ব্যবহার করা হয়।
 * এটি সাধারণ BFS এর মতোই, তবে এখানে `levelSize` ভ্যারিয়েবল ব্যবহার করে আমরা প্রতিটি লেভেলকে আলাদা করতে পারি।
 */