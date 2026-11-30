#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
    // Priority Queue এর জন্য কাস্টম কম্প্যারেটর
    struct compare {
        bool operator()(ListNode* l1, ListNode* l2) {
            return l1->val > l2->val; // Min-Heap
        }
    };
    
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        priority_queue<ListNode*, vector<ListNode*>, compare> pq;
        
        // সবগুলো লিস্টের প্রথম নোড পুশ করছি
        for (ListNode* head : lists) {
            if (head != nullptr) {
                pq.push(head);
            }
        }
        
        ListNode* dummy = new ListNode(0);
        ListNode* tail = dummy;
        
        while (!pq.empty()) {
            ListNode* smallest = pq.top();
            pq.pop();
            
            tail->next = smallest;
            tail = tail->next;
            
            // যদি ছোট নোডটির পরে কোনো নোড থাকে, তাকে পুশ করি
            if (smallest->next != nullptr) {
                pq.push(smallest->next);
            }
        }
        
        ListNode* result = dummy->next;
        delete dummy;
        return result;
    }
};

int main() {
    return 0;
}





























/*
 * Problem: 23. Merge k Sorted Lists (LeetCode Hard)
 * 
 * Approach & Intuition:
 * k টি সর্টেড Linked List দেওয়া আছে। সবগুলো মার্জ করে একটি সর্টেড লিস্ট বানাতে হবে।
 * 
 * Optimal Approach (Min-Heap / Priority Queue):
 * আমরা একটি Min-Heap ব্যবহার করব। 
 * শুরুতে প্রতিটি লিস্টের মাথা (head) Heap এ পুশ করব।
 * Heap থেকে সবচেয়ে ছোট ভ্যালুটি বের করে আমাদের রেজাল্ট লিস্টে যোগ করব।
 * যে নোডটি বের করলাম, যদি তার কোনো next নোড থাকে, তবে তাকে আবার Heap এ পুশ করব।
 * এভাবে Heap খালি না হওয়া পর্যন্ত চলতে থাকবে।
 * 
 * Time Complexity: O(N log k) - N হলো মোট নোড সংখ্যা, k হলো লিস্টের সংখ্যা।
 * Space Complexity: O(k) - Heap এ একসাথে সর্বোচ্চ k টি নোড থাকতে পারে।
 */