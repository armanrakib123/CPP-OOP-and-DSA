#include <iostream>
#include <stack>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        stack<int> s1, s2;
        
        while (l1 != nullptr) {
            s1.push(l1->val);
            l1 = l1->next;
        }
        while (l2 != nullptr) {
            s2.push(l2->val);
            l2 = l2->next;
        }
        
        ListNode* head = nullptr;
        int carry = 0;
        
        while (!s1.empty() || !s2.empty() || carry != 0) {
            int val1 = 0;
            if (!s1.empty()) {
                val1 = s1.top(); s1.pop();
            }
            
            int val2 = 0;
            if (!s2.empty()) {
                val2 = s2.top(); s2.pop();
            }
            
            int sum = val1 + val2 + carry;
            carry = sum / 10;
            
            // নতুন নোড তৈরি করে বর্তমান হেডের আগে যুক্ত করা
            ListNode* newNode = new ListNode(sum % 10);
            newNode->next = head;
            head = newNode; // হেড আপডেট করা
        }
        
        return head;
    }
};

int main() {
    return 0;
}





















/*
 * Problem: 445. Add Two Numbers II (LeetCode Medium)
 * 
 * Approach & Intuition:
 * আগের সমস্যার মতোই, কিন্তু এবার সংখ্যাগুলো সঠিক অর্ডারে (forward order) দেওয়া আছে (যেমন: 3->4->2 মানে 342)।
 * শর্ত হলো: লিস্টগুলোকে উল্টানো (reverse) যাবে না।
 * 
 * Optimal Approach (Using Stacks):
 * যেহেতু পেছন দিক থেকে যোগ করা শুরু করতে হবে (এককের ঘর থেকে), আমরা দুটি স্ট্যাক (Stack) ব্যবহার করব।
 * লিস্ট ট্রাভার্স করে সব ভ্যালু স্ট্যাকে রাখব।
 * এরপর স্ট্যাক থেকে পপ (pop) করে যোগ করব। নতুন নোডগুলো সবসময় রেজাল্ট লিস্টের শুরুতে (head এর আগে) যুক্ত করব।
 * 
 * Time Complexity: O(m + n)
 * Space Complexity: O(m + n) - স্ট্যাকের জন্য।
 */