#include <iostream>
#include <queue>

using namespace std;

class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}
    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}
};


class Solution {
public:
    Node* connect(Node* root) {
        if (root == nullptr) return nullptr;
        
        queue<Node*> q;
        q.push(root);
        
        while (!q.empty()) {
            int levelSize = q.size();
            Node* prevNode = nullptr; // বর্তমান লেভেলের আগের নোডটি মনে রাখার জন্য
            
            for (int i = 0; i < levelSize; i++) {
                Node* currNode = q.front();
                q.pop();
                
                // আগের নোডটি যদি থাকে, তবে তার next কে বর্তমান নোডে পয়েন্ট করানো
                if (prevNode != nullptr) {
                    prevNode->next = currNode;
                }
                prevNode = currNode; // বর্তমান নোডটি এখন আগের নোড হয়ে গেল
                
                if (currNode->left) q.push(currNode->left);
                if (currNode->right) q.push(currNode->right);
            }
            // লেভেলের শেষের নোডের next এমনিতেই NULL থাকবে
        }
        
        return root;
    }
};

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    
    Solution sol;
    sol.connect(root);
    
    cout << "Root next: " << (root->next ? to_string(root->next->val) : "NULL") << endl; // NULL
    cout << "Left child next: " << (root->left->next ? to_string(root->left->next->val) : "NULL") << endl; // 3
    
    return 0;
}






















/*
 * Problem: 116. Populating Next Right Pointers in Each Node (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি Perfect Binary Tree দেওয়া আছে। এর প্রতিটি নোডের সাথে একটি `next` পয়েন্টার আছে যা শুরুতে NULL থাকে।
 * আমাদের কাজ হলো প্রতিটি নোডের `next` পয়েন্টারকে তার ঠিক ডানদিকের নোডের সাথে যুক্ত করা।
 * যদি ডানদিকে কোনো নোড না থাকে, তবে `next` পয়েন্টার NULL থাকবে।
 * 
 * Optimal Approach 1 (BFS with Queue): O(N) Space
 * আমরা Level Order Traversal করতে পারি এবং প্রতিটি লেভেলে আগের নোডের `next` কে বর্তমান নোডের সাথে পয়েন্ট করাতে পারি।
 * 
 * Optimal Approach 2 (Without Queue): O(1) Space
 * যেহেতু এটি একটি Perfect Binary Tree, আমরা আগের লেভেলের `next` পয়েন্টারগুলো ব্যবহার করে বর্তমান লেভেলকে লিংক করতে পারি।
 * 
 * Time Complexity: O(N)
 * Space Complexity: Queue ব্যবহার করলে O(N), না করলে O(1)। (আমি এখানে Queue দেখাচ্ছি কারণ এটি Queue এর চ্যাপ্টার)।
 */