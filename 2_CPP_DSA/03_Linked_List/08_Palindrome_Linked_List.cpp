#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    bool isPalindrome(ListNode* head) {
        if (head == nullptr || head->next == nullptr) return true;
        
        // Step 1: Find middle
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        
        // Step 2: Reverse second half
        ListNode* prev = nullptr;
        ListNode* curr = slow;
        while (curr != nullptr) {
            ListNode* nextTemp = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextTemp;
        }
        
        // Step 3: Compare both halves
        ListNode* left = head;
        ListNode* right = prev; // reverse করা অংশের মাথা
        
        while (right != nullptr) {
            if (left->val != right->val) {
                return false;
            }
            left = left->next;
            right = right->next;
        }
        
        return true;
    }
};

int main() {
    return 0;
}























/*
 * Problem: 234. Palindrome Linked List (LeetCode Easy)
 * 
 * Approach & Intuition:
 * চেক করতে হবে একটি Linked List প্যালিনড্রোম কি না (সামনে থেকে এবং পেছন থেকে সমান কি না)।
 * 
 * Optimal Approach (Find Middle -> Reverse Half -> Compare):
 * ১. প্রথমে Fast & Slow পয়েন্টার দিয়ে লিস্টের মাঝখানের নোড (middle) বের করব।
 * ২. মাঝখানের পর থেকে শেষ পর্যন্ত লিস্টের অংশটুকু reverse (উল্টো) করব।
 * ৩. এরপর head থেকে এবং reverse করা অংশ থেকে ১টি করে নোড মিলিয়ে দেখব।
 * ৪. (ঐচ্ছিক) লিস্টটিকে আবার আগের অবস্থায় ফিরিয়ে আনা যায়।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */