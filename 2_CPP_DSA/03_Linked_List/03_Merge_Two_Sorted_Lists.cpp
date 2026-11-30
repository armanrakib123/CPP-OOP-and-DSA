#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        // একটি ডামি নোড নিচ্ছি যাতে কোড সিম্পল থাকে
        ListNode* dummy = new ListNode(-1);
        ListNode* tail = dummy;
        
        while (list1 != nullptr && list2 != nullptr) {
            if (list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }
        
        // যদি list1 বা list2 এর কিছু বাকি থাকে
        if (list1 != nullptr) tail->next = list1;
        if (list2 != nullptr) tail->next = list2;
        
        ListNode* head = dummy->next;
        delete dummy; // মেমরি লিক এড়াতে ডামি ডিলিট করছি
        return head;
    }
};

int main() {
    // Test code would be large to write here, assuming basic understanding
    return 0;
}

























/*
 * Problem: 21. Merge Two Sorted Lists (LeetCode Easy)
 * 
 * Approach & Intuition:
 * দুটি সর্টেড Linked List দেওয়া আছে। এদেরকে মার্জ করে একটি সর্টেড লিস্ট বানাতে হবে।
 * 
 * Optimal Approach (Dummy Node + Two Pointers):
 * আমরা একটি Dummy Node তৈরি করব যা আমাদের নতুন লিস্টের শুরু নির্দেশ করবে।
 * এরপর আমরা দুটি লিস্টের মাথা (head) তুলনা করব। যেটি ছোট, সেটিকে Dummy Node এর next এ যুক্ত করব এবং সেই লিস্টের মাথা সামনে এগোব।
 * শেষে যদি কোনো লিস্টে নোড বাকি থাকে, তবে সেটি সরাসরি যুক্ত করে দেব।
 * 
 * Time Complexity: O(m + n)
 * Space Complexity: O(1) - ইন-প্লেস মার্জিং।
 */