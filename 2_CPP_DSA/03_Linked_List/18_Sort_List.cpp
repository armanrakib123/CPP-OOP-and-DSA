#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* sortList(ListNode* head) {
        if (head == nullptr || head->next == nullptr) return head;
        
        // Step 1: Split the list into two halves
        ListNode* mid = getMid(head);
        ListNode* left = head;
        ListNode* right = mid->next;
        mid->next = nullptr; // সংযোগ বিচ্ছিন্ন করা
        
        // Step 2: Recursively sort both halves
        left = sortList(left);
        right = sortList(right);
        
        // Step 3: Merge the sorted halves
        return merge(left, right);
    }
    
private:
    ListNode* getMid(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head->next; // যেন জোড় সংখ্যার ক্ষেত্রে প্রথম মাঝখানেরটি পাই
        
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }
    
    ListNode* merge(ListNode* l1, ListNode* l2) {
        ListNode* dummy = new ListNode(-1);
        ListNode* tail = dummy;
        
        while (l1 != nullptr && l2 != nullptr) {
            if (l1->val <= l2->val) {
                tail->next = l1;
                l1 = l1->next;
            } else {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next;
        }
        
        if (l1 != nullptr) tail->next = l1;
        if (l2 != nullptr) tail->next = l2;
        
        ListNode* res = dummy->next;
        delete dummy;
        return res;
    }
};

int main() {
    return 0;
}























/*
 * Problem: 148. Sort List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি Linked List কে O(n log n) টাইমে এবং O(1) এক্সট্রা স্পেসে সর্ট (Sort) করতে হবে।
 * 
 * Optimal Approach (Merge Sort for Linked List):
 * ১. প্রথমে Fast এবং Slow পয়েন্টার দিয়ে লিস্টের মাঝখান (middle) বের করে লিস্টকে দুই ভাগে ভাগ করব।
 * ২. রিকার্সিভলি বাম অংশ এবং ডান অংশকে সর্ট করব।
 * ৩. এরপর দুটি সর্টেড লিস্টকে মার্জ (Merge Two Sorted Lists) করব।
 * 
 * Time Complexity: O(n log n)
 * Space Complexity: O(log n) - রিকার্শন স্ট্যাকের জন্য (বলা হয় টপ-ডাউন এর স্পেস O(log n), পুরোপুরি O(1) করতে বটম-আপ অ্যাপ্রোচ লাগে, তবে ইন্টারভিউতে টপ-ডাউন এক্সেপ্টেড)।
 */