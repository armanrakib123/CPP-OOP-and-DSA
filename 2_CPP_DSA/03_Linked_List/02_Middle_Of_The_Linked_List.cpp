#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    ListNode* middleNode(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        
        // fast এবং fast->next NULL না হওয়া পর্যন্ত চলবে
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;       // ১ ধাপ
            fast = fast->next->next; // ২ ধাপ
        }
        
        return slow;
    }
};

int main() {
    Solution sol;
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(5);
    
    ListNode* middle = sol.middleNode(head);
    cout << "Middle Node Value: " << middle->val << endl; // Output: 3
    
    return 0;
}





















/*
 * Problem: 876. Middle of the Linked List (LeetCode Easy)
 * 
 * Approach & Intuition:
 * Linked List এর মাঝখানের (middle) নোডটি বের করতে হবে। যদি দুটি মাঝখানের নোড থাকে (জোড় সংখ্যক নোড হলে), তবে দ্বিতীয়টি রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Fast & Slow Pointers / Tortoise and Hare):
 * আমরা দুটি পয়েন্টার নেব: slow এবং fast.
 * slow প্রতি ধাপে ১টি নোড এগোবে, এবং fast প্রতি ধাপে ২টি নোড এগোবে।
 * যখন fast শেষ প্রান্তে বা NULL এ পৌঁছাবে, তখন slow ঠিক মাঝখানে থাকবে।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স।
 * Space Complexity: O(1)
 */