#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode* curr = head;
        
        while (curr != nullptr && curr->next != nullptr) {
            if (curr->val == curr->next->val) {
                // ডুপ্লিকেট পাওয়া গেছে
                ListNode* temp = curr->next;
                curr->next = curr->next->next;
                delete temp; // মেমরি ফ্রি করা
            } else {
                curr = curr->next;
            }
        }
        
        return head;
    }
};

int main() {
    return 0;
}

























/*
 * Problem: 83. Remove Duplicates from Sorted List (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি সর্টেড Linked List থেকে ডুপ্লিকেট নোডগুলো মুছে ফেলতে হবে।
 * 
 * Optimal Approach:
 * যেহেতু লিস্টটি সর্টেড, তাই ডুপ্লিকেট নোডগুলো পাশাপাশি থাকবে।
 * একটি পয়েন্টার (curr) দিয়ে লিস্টটি ট্রাভার্স করব।
 * যদি curr->val এবং curr->next->val সমান হয়, তবে curr->next কে ডিলিট করে curr->next = curr->next->next করে দেব।
 * অন্যথায় curr কে সামনে এগোব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */