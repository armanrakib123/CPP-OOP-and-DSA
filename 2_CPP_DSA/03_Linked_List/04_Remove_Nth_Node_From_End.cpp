#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode* dummy = new ListNode(0);
        dummy->next = head;
        
        ListNode* slow = dummy;
        ListNode* fast = dummy;
        
        // fast কে n ধাপ সামনে নেওয়া
        for (int i = 0; i <= n; i++) {
            fast = fast->next;
        }
        
        // fast শেষ প্রান্তে পৌঁছানো পর্যন্ত দুটোই এগোবে
        while (fast != nullptr) {
            slow = slow->next;
            fast = fast->next;
        }
        
        // slow এখন ডিলিট করার নোডের ঠিক আগে আছে
        ListNode* toDelete = slow->next;
        slow->next = slow->next->next;
        delete toDelete;
        
        ListNode* newHead = dummy->next;
        delete dummy;
        return newHead;
    }
};

int main() {
    return 0;
}

























/*
 * Problem: 19. Remove Nth Node From End of List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * Linked List এর পেছন দিক থেকে n-তম নোডটি ডিলিট করতে হবে।
 * 
 * Optimal Approach (One Pass with Two Pointers):
 * আমরা একটি Dummy Node ব্যবহার করব (head ডিলিট হলে কাজে দেবে)।
 * দুটি পয়েন্টার নেব: slow এবং fast.
 * প্রথমে fast কে n ধাপ সামনে এগিয়ে দেব।
 * এরপর slow এবং fast উভয়কেই একসাথে ১ ধাপ করে এগোব যতক্ষণ না fast শেষ নোডে পৌঁছায়।
 * তখন slow ঠিক ডিলিট করার নোডের আগের নোডে থাকবে। এরপর শুধু slow->next = slow->next->next করে দেব।
 * 
 * Time Complexity: O(L) - যেখানে L লিস্টের দৈর্ঘ্য (একবার ট্রাভার্স)।
 * Space Complexity: O(1)
 */