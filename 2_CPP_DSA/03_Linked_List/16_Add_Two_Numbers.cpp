#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* dummy = new ListNode(0);
        ListNode* curr = dummy;
        int carry = 0;
        
        while (l1 != nullptr || l2 != nullptr || carry != 0) {
            int val1 = (l1 != nullptr) ? l1->val : 0;
            int val2 = (l2 != nullptr) ? l2->val : 0;
            
            int sum = val1 + val2 + carry;
            carry = sum / 10;
            
            curr->next = new ListNode(sum % 10);
            curr = curr->next;
            
            if (l1 != nullptr) l1 = l1->next;
            if (l2 != nullptr) l2 = l2->next;
        }
        
        ListNode* result = dummy->next;
        delete dummy;
        return result;
    }
};

int main() {
    return 0;
}























/*
 * Problem: 2. Add Two Numbers (LeetCode Medium)
 * 
 * Approach & Intuition:
 * দুটি Linked List এ দুটি সংখ্যা উল্টোভাবে (reverse order) দেওয়া আছে (যেমন: 342 দেওয়া আছে 2->4->3 হিসেবে)।
 * এদের যোগ করে যোগফলটিও উল্টোভাবে একটি নতুন Linked List এ রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Elementary Math):
 * দুটি লিস্টের নোডগুলো একে একে যোগ করব। 
 * সাথে আগের কোনো carry থাকলে সেটাও যোগ করব।
 * নতুন যোগফলের শেষ ডিজিটটি (sum % 10) নতুন নোডে রাখব এবং বাকি অংশটি (sum / 10) carry হিসেবে নিয়ে যাব।
 * 
 * Time Complexity: O(max(m, n))
 * Space Complexity: O(max(m, n)) - নতুন লিস্ট বানানোর জন্য।
 */