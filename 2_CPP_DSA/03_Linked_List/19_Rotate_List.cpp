#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        if (head == nullptr || head->next == nullptr || k == 0) return head;
        
        // Step 1: Find length and make it circular
        int length = 1;
        ListNode* tail = head;
        while (tail->next != nullptr) {
            length++;
            tail = tail->next;
        }
        tail->next = head; // Circular বানালাম
        
        // Step 2: Find the new tail
        k = k % length;
        int stepsToNewTail = length - k; // কত ধাপ এগোতে হবে
        
        ListNode* newTail = tail; // আমরা টেইল থেকেই ঘোরা শুরু করতে পারি (বা হেড থেকেও)
        while (stepsToNewTail--) {
            newTail = newTail->next;
        }
        
        // Step 3: Break the circle
        ListNode* newHead = newTail->next;
        newTail->next = nullptr;
        
        return newHead;
    }
};

int main() {
    return 0;
}



























/*
 * Problem: 61. Rotate List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি Linked List কে k বার ডানদিকে রোটেট (rotate) করতে হবে।
 * 
 * Optimal Approach:
 * ১. প্রথমে লিস্টের দৈর্ঘ্য (length) বের করব এবং লিস্টের শেষ নোডের সাথে প্রথম নোড যুক্ত করে একটি চক্র (circle) বানাব।
 * ২. k কে k = k % length করে নেব (যাতে k এর মান length এর চেয়ে ছোট হয়)।
 * ৩. নতুন হেড হবে (length - k) তম নোডটি এবং নতুন টেইল হবে তার আগেরটি।
 * ৪. নতুন টেইলের next কে NULL করে দেব চক্রটি ভাঙার জন্য।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */