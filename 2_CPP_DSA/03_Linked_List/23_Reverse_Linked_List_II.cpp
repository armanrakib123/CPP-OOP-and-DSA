#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        if (!head || left == right) return head;
        
        ListNode* dummy = new ListNode(0);
        dummy->next = head;
        ListNode* prev = dummy;
        
        // left এর আগের নোডে যাওয়া
        for (int i = 1; i < left; i++) {
            prev = prev->next;
        }
        
        ListNode* curr = prev->next;
        
        // (right - left) বার swap করা
        for (int i = 0; i < right - left; i++) {
            ListNode* temp = curr->next;
            curr->next = temp->next;
            temp->next = prev->next;
            prev->next = temp;
        }
        
        ListNode* newHead = dummy->next;
        delete dummy;
        return newHead;
    }
};

int main() {
    return 0;
}



















/*
 * Problem: 92. Reverse Linked List II (LeetCode Medium)
 * 
 * Approach & Intuition:
 * Linked List এর একটি নির্দিষ্ট অংশ (left থেকে right পর্যন্ত) রিভার্স (reverse) করতে হবে।
 * 
 * Optimal Approach:
 * ১. একটি Dummy Node নেব।
 * ২. left পজিশনের ঠিক আগের নোড (prev) এ যাব।
 * ৩. এরপর prev এর পরের নোডগুলোকে (right - left) বার swap করে সামনে নিয়ে আসব।
 * ৪. এই swap করার ফলে ওই নির্দিষ্ট অংশটি 리ভার্স হয়ে যাবে।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স।
 * Space Complexity: O(1)
 */