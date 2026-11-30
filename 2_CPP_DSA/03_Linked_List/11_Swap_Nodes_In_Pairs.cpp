#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        ListNode* dummy = new ListNode(0);
        dummy->next = head;
        ListNode* prev = dummy;
        
        while (head != nullptr && head->next != nullptr) {
            // নোডগুলো নির্ধারণ করা
            ListNode* firstNode = head;
            ListNode* secondNode = head->next;
            
            // Swap করা
            prev->next = secondNode;
            firstNode->next = secondNode->next;
            secondNode->next = firstNode;
            
            // পরবর্তী জোড়ার জন্য পয়েন্টার সেট করা
            prev = firstNode;
            head = firstNode->next;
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
 * Problem: 24. Swap Nodes in Pairs (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি Linked List দেওয়া আছে। এর পাশাপাশি দুটি নোডকে অদলবদল (swap) করতে হবে।
 * শুধু ভ্যালু বদলালে হবে না, নোডগুলোর পয়েন্টার পরিবর্তন করতে হবে।
 * 
 * Optimal Approach (Iterative with Dummy Node):
 * একটি Dummy Node নেব যার next হবে head। 
 * আমরা prevNode, firstNode, এবং secondNode নামের তিনটি পয়েন্টার নিয়ে কাজ করব।
 * প্রতি ধাপে firstNode এবং secondNode এর পয়েন্টার উল্টে দেব এবং prevNode কে পরের জোড়ার আগে নিয়ে যাব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */