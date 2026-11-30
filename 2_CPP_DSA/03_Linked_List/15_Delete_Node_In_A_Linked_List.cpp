#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    void deleteNode(ListNode* node) {
        // পরের নোডের ডেটা বর্তমান নোডে কপি করা
        node->val = node->next->val;
        
        // পরের নোডটিকে ডিলিট করা
        ListNode* temp = node->next;
        node->next = node->next->next;
        delete temp;
    }
};

int main() {
    return 0;
}


































/*
 * Problem: 237. Delete Node in a Linked List (LeetCode Medium)
 * 
 * Approach & Intuition:
 * আপনাকে একটি Linked List এর head দেওয়া হবে না, শুধু যে নোডটি ডিলিট করতে হবে তার রেফারেন্স দেওয়া হবে (এবং নোডটি কখনো শেষ নোড হবে না)।
 * 
 * Optimal Approach:
 * যেহেতু আমরা এই নোডের আগের নোডটিতে পৌঁছাতে পারব না, আমরা এই নোডটিকে মেমরি থেকে ডিলিট করতে পারব না সরাসরি।
 * তাই আমরা এর পরের নোডের ভ্যালুটি এই নোডে কপি করে আনব (node->val = node->next->val)।
 * এরপর এর পরের নোডটিকে ডিলিট করে দেব (node->next = node->next->next)।
 * এতে করে বাইরের থেকে দেখলে মনে হবে যে মূল নোডটি ডিলিট হয়ে গেছে।
 * 
 * Time Complexity: O(1) - কারণ শুধু ১টি অপারেশন করছি।
 * Space Complexity: O(1)
 */