#include <iostream>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        if (headA == nullptr || headB == nullptr) return nullptr;
        
        ListNode *pA = headA;
        ListNode *pB = headB;
        
        // দুজনেই যতক্ষণ না মিলিত হচ্ছে
        while (pA != pB) {
            // pA শেষ হলে headB তে যাবে, না হলে সামনে এগোবে
            pA = (pA == nullptr) ? headB : pA->next;
            // pB শেষ হলে headA তে যাবে, না হলে সামনে এগোবে
            pB = (pB == nullptr) ? headA : pB->next;
        }
        
        return pA; // মিলিত নোড (অথবা NULL)
    }
};

int main() {
    return 0;
}























/*
 * Problem: 160. Intersection of Two Linked Lists (LeetCode Easy)
 * 
 * Approach & Intuition:
 * দুটি Linked List দেওয়া আছে। তারা কোন নোডটিতে একে অপরের সাথে মিলেছে (Intersect) তা বের করতে হবে।
 * 
 * Optimal Approach (Two Pointers):
 * দুটি পয়েন্টার pA এবং pB নেব যা যথাক্রমে headA এবং headB থেকে শুরু হবে।
 * তারা লিস্ট ট্রাভার্স করবে। যদি pA শেষ প্রান্তে পৌঁছায়, তবে তাকে headB তে পাঠাব। 
 * একইভাবে pB শেষ প্রান্তে পৌঁছালে তাকে headA তে পাঠাব।
 * এভাবে করলে তারা দুজনেই সমান দূরত্ব (lengthA + lengthB) অতিক্রম করবে এবং ঠিক ইন্টারসেকশন পয়েন্টে এসে মিলিত হবে।
 * যদি ইন্টারসেকশন না থাকে, তবে তারা দুজনেই একসাথে NULL এ মিলিত হবে।
 * 
 * Time Complexity: O(m + n)
 * Space Complexity: O(1)
 */