#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Solution {
private:
    unordered_map<TreeNode*, TreeNode*> parentMap;
    
    // DFS দিয়ে প্যারেন্ট নোড ম্যাপিং
    void findParents(TreeNode* node, TreeNode* parent) {
        if (node == nullptr) return;
        if (parent != nullptr) {
            parentMap[node] = parent;
        }
        findParents(node->left, node);
        findParents(node->right, node);
    }

public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        parentMap.clear();
        findParents(root, nullptr);
        
        queue<TreeNode*> q;
        unordered_set<TreeNode*> visited;
        
        q.push(target);
        visited.insert(target);
        
        int currentLevel = 0;
        
        while (!q.empty()) {
            if (currentLevel == k) {
                vector<int> result;
                while (!q.empty()) {
                    result.push_back(q.front()->val);
                    q.pop();
                }
                return result;
            }
            
            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                TreeNode* curr = q.front();
                q.pop();
                
                // বাম চাইল্ড ভিজিট করা
                if (curr->left && !visited.count(curr->left)) {
                    visited.insert(curr->left);
                    q.push(curr->left);
                }
                // ডান চাইল্ড ভিজিট করা
                if (curr->right && !visited.count(curr->right)) {
                    visited.insert(curr->right);
                    q.push(curr->right);
                }
                // প্যারেন্ট ভিজিট করা
                if (parentMap.count(curr) && !visited.count(parentMap[curr])) {
                    visited.insert(parentMap[curr]);
                    q.push(parentMap[curr]);
                }
            }
            currentLevel++;
        }
        
        return {};
    }
};

int main() {
    TreeNode* root = new TreeNode(3);
    TreeNode* target = new TreeNode(5);
    root->left = target;
    root->right = new TreeNode(1);
    target->left = new TreeNode(6);
    target->right = new TreeNode(2);
    
    Solution sol;
    vector<int> res = sol.distanceK(root, target, 2);
    cout << "Nodes at distance 2: ";
    for (int x : res) cout << x << " "; // Output: 1 (LCA path) or other children of target->left/right
    cout << endl;
    return 0;
}

























/*
 * Problem: 863. All Nodes Distance K in Binary Tree (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রি এবং একটি টার্গেট নোড `target` দেওয়া আছে। টার্গেট নোড থেকে ঠিক `k` দূরত্বে থাকা সকল নোডের মান বের করতে হবে।
 * 
 * ট্রিতে সাধারণ চাইল্ড রিলেশনশিপ (প্যারেন্ট থেকে চাইল্ডে নামা) সহজে ট্র্যাক করা গেলেও চাইল্ড থেকে প্যারেন্টে যাওয়া যায় না।
 * তাই আমাদের প্রথমে ট্রিকে একটি আনডিরেক্টেড গ্রাফের (Undirected Graph) মতো রূপান্তর করতে হবে।
 * 
 * Optimal Approach (Parent Mapping + BFS):
 * ১. DFS চালিয়ে প্রতিটি নোডের জন্য তার প্যারেন্ট নোডকে ম্যাপ করব (`parentMap`)।
 * ২. টার্গেট নোড থেকে BFS শুরু করব। আমরা বাম চাইল্ড, ডান চাইল্ড এবং প্যারেন্ট—এই ৩টি দিকেই হাঁটার সুযোগ পাব।
 * ৩. রিডান্ডেন্সি এড়াতে একটি `visited` সেট রাখব।
 * ৪. যখন BFS এর লেভেল `k` তে পৌঁছাবে, কিউতে থাকা নোডগুলোই হবে আমাদের উত্তর।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */