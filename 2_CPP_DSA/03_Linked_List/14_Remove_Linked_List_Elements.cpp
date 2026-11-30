#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* removeElements(ListNode* head, int val) {
        ListNode* dummy = new ListNode(-1);
        dummy->next = head;
        
        ListNode* prev = dummy;
        ListNode* curr = head;
        
        while (curr != nullptr) {
            if (curr->val == val) {
                prev->next = curr->next;
                delete curr;
                curr = prev->next;
            } else {
                prev = curr;
                curr = curr->next;
            }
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
 * Problem: 203. Remove Linked List Elements (LeetCode Easy)
 * 
 * Approach & Intuition:
 * Linked List থেকে এমন সব নোড মুছে ফেলতে হবে যাদের ভ্যালু একটি নির্দিষ্ট 'val' এর সমান।
 * 
 * Optimal Approach (Dummy Node):
 * যদি head এর ভ্যালুই ডিলিট করতে হয়, তবে সমস্যা হতে পারে, তাই একটি Dummy Node ব্যবহার করব।
 * prev পয়েন্টার থাকবে ডামি নোডে এবং curr থাকবে head এ।
 * curr->val যদি val এর সমান হয়, তবে prev->next = curr->next করে দেব (curr ডিলিট হবে)।
 * না হলে prev কে সামনে এগোব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */