#include <iostream>

using namespace std;

// Linked List Node Definition
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* curr = head;
        
        while (curr != nullptr) {
            ListNode* nextTemp = curr->next; // পরবর্তী নোড সেভ করে রাখছি
            curr->next = prev;               // বর্তমান নোডের ডিরেকশন উল্টে দিচ্ছি
            prev = curr;                     // prev কে এক ধাপ সামনে এগোচ্ছি
            curr = nextTemp;                 // curr কে এক ধাপ সামনে এগোচ্ছি
        }
        
        return prev; // নতুন head হবে prev
    }
};

// Helper function to print list
void printList(ListNode* head) {
    while (head != nullptr) {
        cout << head->val << " -> ";
        head = head->next;
    }
    cout << "NULL\n";
}

int main() {
    Solution sol;
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(5);
    
    cout << "Original: ";
    printList(head);
    
    ListNode* reversed = sol.reverseList(head);
    
    cout << "Reversed: ";
    printList(reversed);
    
    return 0;
}






























/*
 * Problem: 206. Reverse Linked List (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি Linked List দেওয়া আছে, এটিকে উল্টো (reverse) করতে হবে।
 * 
 * Optimal Approach (Iterative):
 * আমরা তিনটি পয়েন্টার নেব: prev (আগের নোড), curr (বর্তমান নোড) এবং nextTemp (পরবর্তী নোড)।
 * শুরুতে prev = NULL এবং curr = head.
 * লুপের ভেতরে আমরা curr এর next কে prev এর দিকে ঘুরিয়ে দেব। 
 * এরপর prev এবং curr কে এক ধাপ সামনে নিয়ে যাব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - শুধুমাত্র পয়েন্টার ব্যবহার করছি।
 */