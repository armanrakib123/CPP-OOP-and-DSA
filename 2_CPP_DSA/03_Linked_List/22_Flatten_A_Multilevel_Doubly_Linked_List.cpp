#include <iostream>

using namespace std;

class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};


class Solution {
public:
    Node* flatten(Node* head) {
        if (!head) return nullptr;
        
        Node* curr = head;
        
        while (curr) {
            if (curr->child) {
                // child লিস্টের শেষ (tail) বের করা
                Node* tail = curr->child;
                while (tail->next) {
                    tail = tail->next;
                }
                
                // tail এর সাথে curr->next এর সংযোগ
                if (curr->next) {
                    curr->next->prev = tail;
                    tail->next = curr->next;
                }
                
                // curr এর সাথে child এর সংযোগ
                curr->next = curr->child;
                curr->child->prev = curr;
                
                // child পয়েন্টার মুছে দেওয়া
                curr->child = nullptr;
            }
            curr = curr->next;
        }
        
        return head;
    }
};

int main() {
    return 0;
}



















/*
 * Problem: 430. Flatten a Multilevel Doubly Linked List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি Doubly Linked List আছে যেখানে কোনো নোডের 'child' নোড থাকতে পারে। 
 * child নোডগুলো আবার নিজেদের মধ্যে একটি Doubly Linked List গঠন করে। 
 * পুরো স্ট্রাকচারকে চ্যাপ্টা (flatten) করে একটিমাত্র Doubly Linked List বানাতে হবে।
 * 
 * Optimal Approach (Iterative / DFS):
 * লিস্ট ট্রাভার্স করব। যদি কোনো নোডের child থাকে, তবে:
 * ১. child এর লিস্টের একদম শেষ নোড (tail) খুঁজে বের করব।
 * ২. বর্তমান নোডের next কে ওই tail এর সাথে জোড়া লাগাব (যদি next থাকে)।
 * ৩. বর্তমান নোডের next কে child এর সাথে জোড়া লাগাব।
 * ৪. child পয়েন্টারকে NULL করে দেব।
 * 
 * Time Complexity: O(n) - প্রতিটি নোড খুব বেশি হলে দুবার ভিজিট হবে (child এবং tail খোঁজার সময়)।
 * Space Complexity: O(1)
 */