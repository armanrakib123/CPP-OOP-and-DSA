#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    bool hasCycle(ListNode *head) {
        if (head == nullptr) return false;
        
        ListNode *slow = head;
        ListNode *fast = head;
        
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;       // ১ ধাপ
            fast = fast->next->next; // ২ ধাপ
            
            if (slow == fast) {
                return true; // সাইকেল পাওয়া গেছে
            }
        }
        
        return false;
    }
};

int main() {
    return 0;
}


























/*
 * Problem: 141. Linked List Cycle (LeetCode Easy)
 * 
 * Approach & Intuition:
 * চেক করতে হবে Linked List এ কোনো সাইকেল (Cycle বা লুপ) আছে কি না।
 * 
 * Optimal Approach (Floyd's Cycle-Finding Algorithm / Tortoise and Hare):
 * slow পয়েন্টার ১ ধাপ এবং fast পয়েন্টার ২ ধাপ করে এগোবে।
 * যদি লুপ থাকে, তবে fast পয়েন্টার একসময় slow এর সাথে মিলিত হবে।
 * যদি লুপ না থাকে, তবে fast একসময় NULL এ পৌঁছে যাবে।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */