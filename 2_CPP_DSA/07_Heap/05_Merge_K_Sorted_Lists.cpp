#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// Min-Heap এর জন্য কাস্টম কম্প্যারেটর (Custom Comparator)
struct CompareNode {
    bool operator()(ListNode* const& p1, ListNode* const& p2) {
        return p1->val > p2->val; // Min-Heap এর জন্য > ব্যবহার করা হয়
    }
};

class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        priority_queue<ListNode*, vector<ListNode*>, CompareNode> minHeap;
        
        // প্রতিটি লিস্টের হেড হিপে পুশ করা
        for (ListNode* head : lists) {
            if (head != nullptr) {
                minHeap.push(head);
            }
        }
        
        ListNode* dummy = new ListNode(0);
        ListNode* tail = dummy;
        
        // হিপ থেকে ছোটটি বের করে মার্চ করা
        while (!minHeap.empty()) {
            ListNode* minNode = minHeap.top();
            minHeap.pop();
            
            tail->next = minNode;
            tail = tail->next; // টেইল আপডেট করা
            
            // যদি ছোট নোডটির পরে আরও নোড থাকে, তবে হিপে পুশ করা
            if (minNode->next != nullptr) {
                minHeap.push(minNode->next);
            }
        }
        
        ListNode* head = dummy->next;
        delete dummy;
        return head;
    }
};

int main() {
    // List 1: 1 -> 4 -> 5
    ListNode* l1 = new ListNode(1, new ListNode(4, new ListNode(5)));
    // List 2: 1 -> 3 -> 4
    ListNode* l2 = new ListNode(1, new ListNode(3, new ListNode(4)));
    // List 3: 2 -> 6
    ListNode* l3 = new ListNode(2, new ListNode(6));
    
    vector<ListNode*> lists = {l1, l2, l3};
    Solution sol;
    ListNode* merged = sol.mergeKLists(lists);
    
    cout << "Merged List: ";
    while (merged) {
        cout << merged->val << " -> ";
        merged = merged->next;
    }
    cout << "NULL" << endl;
    // Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6 -> NULL
    
    return 0;
}



























/*
 * Problem: 23. Merge k Sorted Lists (LeetCode Hard) - **FAANG Core**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * K টি সর্টেড লিঙ্কড লিস্ট দেওয়া আছে। এদের সবাইকে মার্চ (merge) করে একটিমাত্র সর্টেড লিঙ্কড লিস্ট বানাতে হবে।
 * 
 * Optimal Approach (Min-Heap):
 * যেহেতু প্রতিটি লিস্ট সর্টেড, তাই পুরো তালিকার সবচেয়ে ছোট উপাদানটি অবশ্যই যেকোনো একটি লিস্টের প্রথম (head) উপাদান হবে।
 * ১. একটি Min-Heap তৈরি করব।
 * ২. প্রতিটি লিঙ্কড লিস্টের প্রথম নোডটি (head) হিপে পুশ করব।
 * ৩. এরপর একটি ডামি (dummy) হেড নোড তৈরি করে, হিপ থেকে সবচেয়ে ছোট নোডটি পপ করব এবং আমাদের মূল লিস্টে যোগ করব।
 * ৪. যে নোডটি পপ করলাম, তার পরবর্তী (next) নোডটি যদি থাকে, তবে সেটি আবার হিপে পুশ করব।
 * ৫. হিপ খালি না হওয়া পর্যন্ত এই কাজ চালিয়ে যাব।
 * 
 * Time Complexity: O(N log K) - যেখানে K হলো লিস্টের সংখ্যা এবং N হলো মোট নোড সংখ্যা। হিপের সাইজ সবসময় K থাকবে।
 * Space Complexity: O(K) - Min-Heap এর জন্য।
 */