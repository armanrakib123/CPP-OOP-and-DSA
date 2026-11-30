#include <iostream>
#include <vector>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};


class Solution {
public:
    vector<ListNode*> splitListToParts(ListNode* head, int k) {
        // Step 1: Find length
        int length = 0;
        ListNode* curr = head;
        while (curr) {
            length++;
            curr = curr->next;
        }
        
        int baseCount = length / k;
        int extraCount = length % k; // এই কয়টি পার্টে ১টি করে বেশি নোড থাকবে
        
        vector<ListNode*> res(k, nullptr);
        curr = head;
        
        for (int i = 0; i < k && curr != nullptr; i++) {
            res[i] = curr;
            // এই পার্টে কয়টি নোড থাকবে
            int currentPartSize = baseCount + (extraCount > 0 ? 1 : 0);
            extraCount--;
            
            // পার্টের শেষ নোডে যাওয়া
            for (int j = 1; j < currentPartSize; j++) {
                curr = curr->next;
            }
            
            // লিস্ট কাটা (split)
            ListNode* nextPart = curr->next;
            curr->next = nullptr;
            curr = nextPart;
        }
        
        return res;
    }
};

int main() {
    return 0;
}























/*
 * Problem: 725. Split Linked List in Parts (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি Linked List কে k টি অংশে (parts) ভাগ করতে হবে। 
 * যদি সমানভাবে ভাগ করা না যায়, তবে প্রথম দিকের অংশগুলোতে একটি করে নোড বেশি থাকবে।
 * 
 * Optimal Approach:
 * ১. প্রথমে লিস্টের দৈর্ঘ্য (length) বের করব।
 * ২. প্রতিটি অংশে কতগুলো নোড থাকবে তা বের করব (baseCount = length / k)।
 * ৩. প্রথম কতগুলো অংশে একটি করে অতিরিক্ত নোড থাকবে তা বের করব (extraCount = length % k)।
 * ৪. এরপর লিস্ট ট্রাভার্স করে করে লিস্টটি কেটে (split) array তে রাখব।
 * 
 * Time Complexity: O(n + k)
 * Space Complexity: O(k) - রেজাল্ট অ্যারের জন্য।
 */