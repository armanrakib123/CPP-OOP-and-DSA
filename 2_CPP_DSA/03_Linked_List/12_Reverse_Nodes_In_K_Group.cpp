#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        if (head == nullptr || k == 1) return head;
        
        // মোট নোডের সংখ্যা গণনা করা
        int count = 0;
        ListNode* curr = head;
        while (curr != nullptr) {
            count++;
            curr = curr->next;
        }
        
        ListNode* dummy = new ListNode(0);
        dummy->next = head;
        ListNode* prev = dummy;
        curr = head;
        
        // যতক্ষণ পুরো k সাইজের গ্রুপ পাওয়া যাবে
        while (count >= k) {
            // curr এর পরের নোডকে curr এর আগে নিয়ে আসার লজিক
            for (int i = 1; i < k; i++) {
                ListNode* temp = curr->next;
                curr->next = temp->next;
                temp->next = prev->next;
                prev->next = temp;
            }
            // পরবর্তী গ্রুপের জন্য prev এবং curr আপডেট
            prev = curr;
            curr = curr->next;
            count -= k;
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
 * Problem: 25. Reverse Nodes in k-Group (LeetCode Hard)
 * 
 * Approach & Intuition:
 * একটি Linked List কে k সাইজের গ্রুপে ভাগ করে প্রতিটি গ্রুপকে রিভার্স করতে হবে। 
 * যদি শেষের গ্রুপটিতে k সংখ্যক নোড না থাকে, তবে সেটি যেমন আছে তেমনই থাকবে।
 * 
 * Optimal Approach (Iterative Segment Reversal):
 * প্রথমে লিস্টের মোট দৈর্ঘ্য বের করব। 
 * এরপর একটি Dummy Node নিয়ে প্রতিটি k সাইজের সেগমেন্টকে রিভার্স করব।
 * রিভার্স করার জন্য ওই সেগমেন্টে k-1 বার লিঙ্কিং পরিবর্তন (swap) করব।
 * যখন বাকি থাকা নোডের সংখ্যা k এর চেয়ে কম হবে, তখন লুপ ব্রেক করব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */