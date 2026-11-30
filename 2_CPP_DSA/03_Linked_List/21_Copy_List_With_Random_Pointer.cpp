#include <iostream>
#include <unordered_map>

using namespace std;

class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};


class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;
        
        // Step 1: Interweave the list with copied nodes
        Node* curr = head;
        while (curr) {
            Node* copy = new Node(curr->val);
            copy->next = curr->next;
            curr->next = copy;
            curr = copy->next;
        }
        
        // Step 2: Assign random pointers for copied nodes
        curr = head;
        while (curr) {
            if (curr->random) {
                curr->next->random = curr->random->next;
            }
            curr = curr->next->next; // skip the copied node
        }
        
        // Step 3: Separate the two lists
        curr = head;
        Node* copyHead = head->next;
        Node* copyCurr = copyHead;
        
        while (curr) {
            curr->next = curr->next->next;
            if (copyCurr->next) {
                copyCurr->next = copyCurr->next->next;
            }
            curr = curr->next;
            copyCurr = copyCurr->next;
        }
        
        return copyHead;
    }
};

int main() {
    return 0;
}






















/*
 * Problem: 138. Copy List with Random Pointer (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি Linked List দেওয়া আছে যেখানে প্রতিটি নোডে next এবং random নামে দুটি পয়েন্টার আছে।
 * এর একটি হুবহু কপি (Deep Copy) তৈরি করতে হবে।
 * 
 * Optimal Approach (O(1) Space - Interweaving Nodes):
 * ১. প্রথমে প্রতিটি নোডের ঠিক পরেই তার একটি কপি নোড তৈরি করে ইনসার্ট করব (A -> A' -> B -> B')।
 * ২. এরপর কপি নোডগুলোর random পয়েন্টার সেট করব (A'->random = A->random->next)।
 * ৩. সবশেষে অরিজিনাল লিস্ট এবং কপি লিস্টকে আলাদা (separate) করে ফেলব।
 * 
 * Time Complexity: O(n) - ৩ বার ট্রাভার্স করতে হবে।
 * Space Complexity: O(1) - নতুন নোডগুলো ছাড়া অতিরিক্ত কোনো স্পেস নেই। (Hash Map দিয়ে করলে O(n) লাগত)।
 */