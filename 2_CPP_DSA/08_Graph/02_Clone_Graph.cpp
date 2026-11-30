#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>

using namespace std;

// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};


class Solution {
private:
    unordered_map<Node*, Node*> cloneMap;

public:
    Node* cloneGraph(Node* node) {
        if (node == nullptr) return nullptr;
        
        // যদি নোডটি ইতিমধ্যে ক্লোন করা থাকে, তবে ক্লোনটি রিটার্ন করো
        if (cloneMap.find(node) != cloneMap.end()) {
            return cloneMap[node];
        }
        
        // নতুন ক্লোন তৈরি করা
        Node* cloneNode = new Node(node->val);
        cloneMap[node] = cloneNode;
        
        // আসল নোডের প্রতিটি নেইবারের জন্য রিকার্সিভলি ক্লোন তৈরি করা
        for (Node* neighbor : node->neighbors) {
            cloneNode->neighbors.push_back(cloneGraph(neighbor));
        }
        
        return cloneNode;
    }
};

int main() {
    // 1 -- 2
    // |    |
    // 4 -- 3
    Node* node1 = new Node(1);
    Node* node2 = new Node(2);
    Node* node3 = new Node(3);
    Node* node4 = new Node(4);
    
    node1->neighbors = {node2, node4};
    node2->neighbors = {node1, node3};
    node3->neighbors = {node2, node4};
    node4->neighbors = {node1, node3};
    
    Solution sol;
    Node* clonedNode = sol.cloneGraph(node1);
    
    cout << "Original Node: " << node1->val << " (Mem: " << node1 << ")" << endl;
    cout << "Cloned Node: " << clonedNode->val << " (Mem: " << clonedNode << ")" << endl;
    
    return 0;
}
























/*
 * Problem: 133. Clone Graph (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি কানেক্টেড আনডিরেক্টেড গ্রাফের (Connected Undirected Graph) একটি রেফারেন্স নোড দেওয়া আছে।
 * আমাদের গ্রাফটির একটি ডিপ কপি (Deep Copy) বানাতে হবে। 
 * এর মানে হলো, আমাদের সম্পূর্ণ নতুন নোড তৈরি করতে হবে যাদের ভ্যালুগুলো এবং কানেকশনগুলো হুবহু আসল গ্রাফের মতো হবে।
 * 
 * Optimal Approach (DFS / BFS with Hash Map):
 * ১. গ্রাফে সাইকেল থাকতে পারে, তাই আমাদের ট্র্যাক রাখতে হবে কোন নোডটি আমরা ইতিমধ্যে ক্লোন করেছি।
 * ২. একটি Hash Map (`unordered_map<Node*, Node*>`) ব্যবহার করব। 
 *    - Key: আসল নোড (Original Node)
 *    - Value: নতুন তৈরি করা নোড (Cloned Node)
 * ৩. DFS বা BFS চালিয়ে প্রতিটি নোডে যাব:
 *    - যদি বর্তমান নোডটি ম্যাপে না থাকে, তবে তার একটি ক্লোন তৈরি করে ম্যাপে রাখব।
 *    - এরপর আসল নোডের নেইবারদের (neighbors) লুপ চালিয়ে তাদের ক্লোনগুলো বর্তমান ক্লোনের নেইবার লিস্টে অ্যাড করব।
 * 
 * Time Complexity: O(V + E) - প্রতিটি নোড ও এজ একবার করে ভিজিট করা হবে।
 * Space Complexity: O(V) - Hash Map এবং DFS স্ট্যাকের জন্য।
 */