#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    ListNode* oddEvenList(ListNode* head) {
        if (head == nullptr) return nullptr;
        
        ListNode* odd = head;
        ListNode* even = head->next;
        ListNode* evenHead = even; // ইভেন লিস্টের শুরু মনে রাখার জন্য
        
        while (even != nullptr && even->next != nullptr) {
            // অড নোডগুলোকে কানেক্ট করা
            odd->next = even->next;
            odd = odd->next;
            
            // ইভেন নোডগুলোকে কানেক্ট করা
            even->next = odd->next;
            even = even->next;
        }
        
        // অড লিস্টের শেষে ইভেন লিস্ট জোড়া দেওয়া
        odd->next = evenHead;
        
        return head;
    }
};

int main() {
    return 0;
}





















/*
 * Problem: 328. Odd Even Linked List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * সমস্ত odd ইনডেক্সের (১ম, ৩য়, ৫ম...) নোডগুলোকে প্রথমে এবং even ইনডেক্সের (২য়, ৪র্থ...) নোডগুলোকে পরে রাখতে হবে। 
 * শর্ত: O(1) Space Complexity তে করতে হবে। (ভ্যালু অড-ইভেন নয়, ইনডেক্স অড-ইভেন)।
 * 
 * Optimal Approach:
 * আমরা odd এবং even নামে দুটি পয়েন্টার রাখব।
 * odd পয়েন্টার odd নোডগুলোকে কানেক্ট করবে (odd->next = even->next)।
 * even পয়েন্টার even নোডগুলোকে কানেক্ট করবে (even->next = odd->next)।
 * একটি ইভেন হেড (evenHead) মনে রাখব যাতে লুপ শেষে অড লিস্টের শেষে ইভেন লিস্টটি জুড়ে দিতে পারি।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */