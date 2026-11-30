#include <iostream>

using namespace std;

class Node {
public:
    int val;
    Node* next;
    Node(int _val) {
        val = _val;
        next = nullptr;
    }
    Node(int _val, Node* _next) {
        val = _val;
        next = _next;
    }
};


class Solution {
public:
    Node* insert(Node* head, int insertVal) {
        Node* newNode = new Node(insertVal);
        
        if (head == nullptr) {
            newNode->next = newNode;
            return newNode;
        }
        
        Node* prev = head;
        Node* curr = head->next;
        bool toInsert = false;
        
        do {
            // Case 1: মাঝে বসার জায়গা
            if (prev->val <= insertVal && insertVal <= curr->val) {
                toInsert = true;
            }
            // Case 2: লিস্টের শেষে/শুরুতে বসার জায়গা
            else if (prev->val > curr->val) {
                if (insertVal >= prev->val || insertVal <= curr->val) {
                    toInsert = true;
                }
            }
            
            if (toInsert) {
                prev->next = newNode;
                newNode->next = curr;
                return head;
            }
            
            prev = curr;
            curr = curr->next;
        } while (prev != head); // পুরো একবার ঘুরা
        
        // Case 3: সব ভ্যালু সমান হলে
        prev->next = newNode;
        newNode->next = curr;
        
        return head;
    }
};

int main() {
    return 0;
}
























/*
 * Problem: 708. Insert into a Sorted Circular Linked List (LeetCode Medium / Premium)
 * 
 * Approach & Intuition:
 * একটি সর্টেড Circular Linked List এ একটি নতুন নোড (insertVal) এমনভাবে যুক্ত করতে হবে যেন লিস্টটি সর্টেড থাকে।
 * 
 * Optimal Approach:
 * যদি লিস্ট ফাঁকা থাকে, নতুন নোড বানিয়ে তার next কে নিজের দিকেই পয়েন্ট করিয়ে রিটার্ন করব।
 * ট্রাভার্স করার সময় ৩টি অবস্থা হতে পারে:
 * ১. prev->val <= insertVal <= curr->val (সাধারণভাবে মাঝে বসা)।
 * ২. prev->val > curr->val (লিস্টের শেষ থেকে শুরুতে আসার সময়) এবং 
 *    insertVal সবচেয়ে বড় (insertVal >= prev->val) অথবা সবচেয়ে ছোট (insertVal <= curr->val)।
 * ৩. যদি পুরো লিস্ট একবার ঘুরে আসি (অর্থাৎ সব ভ্যালু সমান), তবে যেকোনো জায়গায় বসালেই হবে।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */