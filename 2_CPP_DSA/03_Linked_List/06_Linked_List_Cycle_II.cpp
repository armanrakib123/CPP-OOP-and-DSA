#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode *detectCycle(ListNode *head) {
        if (head == nullptr) return nullptr;
        
        ListNode *slow = head;
        ListNode *fast = head;
        bool hasCycle = false;
        
        // Phase 1: সাইকেল আছে কি না চেক
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
            
            if (slow == fast) {
                hasCycle = true;
                break;
            }
        }
        
        // যদি সাইকেল না থাকে
        if (!hasCycle) return nullptr;
        
        // Phase 2: সাইকেলের শুরুর নোড বের করা
        fast = head; // fast কে শুরুতে নিয়ে আসলাম
        while (slow != fast) {
            slow = slow->next; // এখন দুটোই ১ ধাপ করে এগোবে
            fast = fast->next;
        }
        
        return slow; // অথবা fast, কারণ তারা এক জায়গাতেই আছে
    }
};

int main() {
    return 0;
}























/*
 * Problem: 142. Linked List Cycle II (LeetCode Medium)
 * 
 * Approach & Intuition:
 * সাইকেল থাকলে সাইকেলটি ঠিক কোন নোড থেকে শুরু হয়েছে তা বের করতে হবে।
 * 
 * Optimal Approach (Floyd's Cycle Detection Phase 2):
 * প্রথমে আগের নিয়মে সাইকেল আছে কি না তা চেক করব। 
 * slow এবং fast মিলিত হওয়ার পর, আমরা fast কে একদম শুরুতে (head) নিয়ে আসব। 
 * এরপর slow এবং fast দুটোকেই ১ ধাপ করে এগোব। 
 * তারা যেখানে মিলিত হবে, সেটিই হলো সাইকেলের শুরুর পয়েন্ট। 
 * (এটি গাণিতিকভাবে প্রমাণিত)।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */