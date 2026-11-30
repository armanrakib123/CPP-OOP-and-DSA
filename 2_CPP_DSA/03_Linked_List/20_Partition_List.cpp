#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    ListNode* partition(ListNode* head, int x) {
        ListNode* smallerHead = new ListNode(0);
        ListNode* greaterHead = new ListNode(0);
        
        ListNode* smaller = smallerHead;
        ListNode* greater = greaterHead;
        
        ListNode* curr = head;
        while (curr != nullptr) {
            if (curr->val < x) {
                smaller->next = curr;
                smaller = smaller->next;
            } else {
                greater->next = curr;
                greater = greater->next;
            }
            curr = curr->next;
        }
        
        // greater লিস্টের শেষে সাইকেল তৈরি হতে পারে, তাই NULL করা জরুরি
        greater->next = nullptr;
        
        // দুটি লিস্ট জোড়া লাগানো
        smaller->next = greaterHead->next;
        
        ListNode* newHead = smallerHead->next;
        delete smallerHead;
        delete greaterHead;
        
        return newHead;
    }
};

int main() {
    return 0;
}
























/*
 * Problem: 86. Partition List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি Linked List এবং একটি ভ্যালু x দেওয়া আছে। 
 * লিস্টটিকে এমনভাবে সাজাতে হবে যেন x এর চেয়ে ছোট সব নোডগুলো x এর সমান বা বড় নোডগুলোর আগে থাকে। 
 * তবে নোডগুলোর নিজেদের ভেতরের রিলেটিভ অর্ডার (relative order) ঠিক থাকতে হবে।
 * 
 * Optimal Approach (Two Separate Lists):
 * আমরা দুটি ডামি নোড (smallerHead এবং greaterHead) নেব।
 * যে নোডগুলোর মান x এর চেয়ে ছোট, সেগুলোকে smaller লিস্টে যোগ করব। 
 * যেগুলোর মান x এর সমান বা বড়, সেগুলোকে greater লিস্টে যোগ করব।
 * সবশেষে smaller লিস্টের টেইলের সাথে greater লিস্টের হেড জোড়া লাগিয়ে দেব 
 * এবং greater লিস্টের টেইলটিকে NULL করে দেব (সাইকেল এড়াতে)।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */