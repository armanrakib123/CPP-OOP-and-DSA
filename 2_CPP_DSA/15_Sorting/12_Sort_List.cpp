#include <iostream>

using namespace std;

// Definition for singly-linked list.
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};


class Solution {
private:
    // মিডল নোড বের করার ফাংশন
    ListNode* getMid(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        ListNode* prev = nullptr;
        
        while (fast != nullptr && fast->next != nullptr) {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }
        
        // লিস্টকে দুই ভাগে কাটার জন্য
        if (prev != nullptr) {
            prev->next = nullptr; 
        }
        
        return slow;
    }
    
    // দুটি সর্টেড লিস্ট মার্জ করার ফাংশন
    ListNode* merge(ListNode* list1, ListNode* list2) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        
        while (list1 != nullptr && list2 != nullptr) {
            if (list1->val < list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }
        
        if (list1 != nullptr) tail->next = list1;
        if (list2 != nullptr) tail->next = list2;
        
        return dummy.next;
    }

public:
    ListNode* sortList(ListNode* head) {
        // Base case
        if (head == nullptr || head->next == nullptr) {
            return head;
        }
        
        // ১. মাঝের নোড বের করে কাটা
        ListNode* mid = getMid(head);
        
        // ২. দুই অংশ সর্ট করা
        ListNode* left = sortList(head);
        ListNode* right = sortList(mid);
        
        // ৩. মার্জ করা
        return merge(left, right);
    }
};

void printList(ListNode* head) {
    while (head != nullptr) {
        cout << head->val << " -> ";
        head = head->next;
    }
    cout << "NULL" << endl;
}

int main() {
    ListNode* head = new ListNode(4, new ListNode(2, new ListNode(1, new ListNode(3))));
    
    Solution sol;
    ListNode* sortedHead = sol.sortList(head);
    
    cout << "Sorted List: ";
    printList(sortedHead);
    // Output: 1 -> 2 -> 3 -> 4 -> NULL
    
    return 0;
}



























/*
 * Problem: 148. Sort List (LeetCode Medium) - **FAANG Merge Sort on LinkedList**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সিঙ্গলি লিঙ্কড লিস্ট দেওয়া আছে। একে O(N log N) সময়ে এবং O(1) এক্সট্রা স্পেসে সর্ট করতে হবে।
 * লিঙ্কড লিস্টের জন্য "Merge Sort" হলো সবচেয়ে ভালো চয়েস (কারণ এতে রেন্ডম অ্যাক্সেস দরকার হয় না)।
 * 
 * Optimal Approach (Merge Sort - Fast and Slow Pointers):
 * ১. `sortList`: 
 *    - লিস্টের মিডল (মাঝের নোড) বের করব। (Fast & Slow pointer ব্যবহার করে)।
 *    - লিস্টটিকে মাঝখান থেকে দুই ভাগে কেটে ফেলব (`prev_slow->next = null`)।
 *    - বাম ও ডান অংশকে রিকার্সিভলি `sortList` কল করব।
 *    - শেষে `merge` ফাংশন কল করে দুটি অংশকে জোড়া লাগাব।
 * ২. `merge`:
 *    - দুটি সর্টেড লিঙ্কড লিস্টকে মার্জ করার ক্লাসিক লজিক (Dummy node ব্যবহার করে)।
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(log N) (Recursion Stack) - যদিও প্রশ্নে O(1) বলা হয়েছে, রিকার্সিভ অ্যাপ্রোচকে স্ট্যান্ডার্ড ধরা হয়। 
 *                    একেবারে O(1) করতে চাইলে Bottom-Up Merge Sort করতে হবে।
 */