#include <iostream>
#include <unordered_map>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    ListNode* removeZeroSumSublists(ListNode* head) {
        ListNode* dummy = new ListNode(0);
        dummy->next = head;
        
        unordered_map<int, ListNode*> prefixMap;
        int prefixSum = 0;
        
        // প্রথম পাস: ম্যাপে প্রিফিক্স সাম রাখা (সবশেষ নোডটি আপডেট হবে)
        for (ListNode* curr = dummy; curr != nullptr; curr = curr->next) {
            prefixSum += curr->val;
            prefixMap[prefixSum] = curr;
        }
        
        // দ্বিতীয় পাস: জিরো সাম অংশগুলো স্কিপ করে কানেকশন তৈরি
        prefixSum = 0;
        for (ListNode* curr = dummy; curr != nullptr; curr = curr->next) {
            prefixSum += curr->val;
            // যদি মাঝে জিরো সাম থাকে, তবে ম্যাপ থেকে সর্বশেষ নোডটি পাব এবং কানেক্ট করব
            curr->next = prefixMap[prefixSum]->next;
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
 * Problem: 1171. Remove Zero Sum Consecutive Nodes from Linked List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * লিস্ট থেকে এমন পরপর (consecutive) নোডগুলো মুছে ফেলতে হবে যাদের যোগফল শূন্য (0) হয়।
 * 
 * Optimal Approach (Prefix Sum + Hash Map):
 * একটি Dummy Node নেব।
 * আমরা প্রথম থেকে প্রিফিক্স সাম (Prefix Sum) বের করব এবং একটি Hash Map এ {prefixSum : Node} সেভ করব।
 * যদি কোনো প্রিফিক্স সাম আগে থেকেই ম্যাপে থাকে, তার মানে হলো আগের ওই সাম এর পরের নোড থেকে বর্তমান নোড পর্যন্ত যোগফল 0।
 * তখন আমরা আগের নোডের next কে বর্তমান নোডের next এর সাথে কানেক্ট করে দেব (মাঝখানেরগুলো ডিলিট)।
 * 
 * Time Complexity: O(n) - দুবার ট্রাভার্স (একবার ম্যাপ বানাতে, আরেকবার কানেক্ট করতে)।
 * Space Complexity: O(n) - Hash Map এর জন্য।
 */