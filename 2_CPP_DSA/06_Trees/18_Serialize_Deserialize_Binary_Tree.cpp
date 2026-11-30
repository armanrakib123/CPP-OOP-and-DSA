#include <iostream>
#include <string>
#include <sstream>
#include <queue>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};


class Codec {
public:
    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        if (root == nullptr) return "";
        
        string s = "";
        queue<TreeNode*> q;
        q.push(root);
        
        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();
            
            if (curr == nullptr) {
                s += "null,";
            } else {
                s += to_string(curr->val) + ",";
                q.push(curr->left);
                q.push(curr->right);
            }
        }
        return s;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        if (data.empty()) return nullptr;
        
        stringstream ss(data);
        string item;
        vector<string> nodes;
        
        // কমা দিয়ে স্প্লিট করা
        while (getline(ss, item, ',')) {
            nodes.push_back(item);
        }
        
        TreeNode* root = new TreeNode(stoi(nodes[0]));
        queue<TreeNode*> q;
        q.push(root);
        
        int i = 1;
        while (!q.empty() && i < nodes.size()) {
            TreeNode* parent = q.front();
            q.pop();
            
            // বাম চাইল্ড সেট করা
            if (nodes[i] != "null") {
                parent->left = new TreeNode(stoi(nodes[i]));
                q.push(parent->left);
            }
            i++;
            
            // ডান চাইল্ড সেট করা
            if (i < nodes.size() && nodes[i] != "null") {
                parent->right = new TreeNode(stoi(nodes[i]));
                q.push(parent->right);
            }
            i++;
        }
        
        return root;
    }
};

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->right->left = new TreeNode(4);
    
    Codec codec;
    string serialized = codec.serialize(root);
    cout << "Serialized: " << serialized << endl; // Output: 1,2,3,null,null,4,null,null,null,
    
    TreeNode* deserialized = codec.deserialize(serialized);
    cout << "Deserialized Root Right Left Val: " << deserialized->right->left->val << endl; // Output: 4
    
    return 0;
}
























/*
 * Problem: 297. Serialize and Deserialize Binary Tree (LeetCode Hard) - **FAANG System Design & Hard**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি বাইনারি ট্রিকে একটি স্ট্রিংয়ে রূপান্তর (Serialize) করতে হবে এবং আবার সেই স্ট্রিং থেকে ট্রিটি ফিরিয়ে আনতে (Deserialize) হবে।
 * 
 * Optimal Approach (BFS / Level Order):
 * ১. Serialize: আমরা সাধারণ BFS (Level Order) চালাব। 
 *    যদি কোনো নোড NULL হয়, তবে স্ট্রিংয়ে "null," অ্যাড করব। যদি ভ্যালিড নোড হয়, তবে তার ভ্যালু এবং কমা "," অ্যাড করব।
 * ২. Deserialize: স্ট্রিংটিকে কমা দিয়ে স্প্লিট করে টোকেনগুলো কিউতে নেব।
 *    আবার BFS লজিক দিয়ে ট্রি রিকনস্ট্রাক্ট করব। প্রথম টোকেনটি রুট। 
 *    এরপর কিউ থেকেপ্যারেন্ট বের করে পরবর্তী দুটি টোকেনকে তার বাম ও ডান চাইল্ড হিসেবে সেট করব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */