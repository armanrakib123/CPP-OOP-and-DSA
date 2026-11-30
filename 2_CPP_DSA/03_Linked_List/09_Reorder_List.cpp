#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    void reorderList(ListNode* head) {
        if (head == nullptr || head->next == nullptr) return;
        
        // Step 1: Find middle
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        
        // Step 2: Reverse the second half
        ListNode* prev = nullptr;
        ListNode* curr = slow->next;
        slow->next = nullptr; // প্রথম অর্ধেকের শেষ
        while (curr != nullptr) {
            ListNode* nextTemp = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextTemp;
        }
        
        // Step 3: Merge the two halves
        ListNode* first = head;
        ListNode* second = prev;
        
        while (second != nullptr) {
            ListNode* temp1 = first->next;
            ListNode* temp2 = second->next;
            
            first->next = second;
            second->next = temp1;
            
            first = temp1;
            second = temp2;
        }
    }
};

int main() {
    return 0;
}






















/*
 * Problem: 143. Reorder List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * লিস্টটি L0 → L1 → … → Ln-1 → Ln ফর্মে আছে। এটিকে L0 → Ln → L1 → Ln-1 → L2 → Ln-2 ফর্মে রি-অর্ডার করতে হবে।
 * 
 * Optimal Approach (Middle + Reverse + Merge):
 * ১. Fast & Slow পয়েন্টার দিয়ে লিস্টের মাঝখান (middle) বের করব।
 * ২. মাঝখানের পরের অংশটুকু reverse করব।
 * ৩. এরপর প্রথম অর্ধেক এবং রিভার্স করা দ্বিতীয় অর্ধেককে একটির পর একটি করে মার্জ (merge) করব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */