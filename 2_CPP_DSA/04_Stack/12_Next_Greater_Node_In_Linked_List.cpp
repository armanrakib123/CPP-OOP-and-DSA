#include <iostream>
#include <vector>
#include <stack>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    vector<int> nextLargerNodes(ListNode* head) {
        vector<int> nums;
        
        // Step 1: Linked List থেকে ডেটা Vector এ নেওয়া
        ListNode* curr = head;
        while (curr != nullptr) {
            nums.push_back(curr->val);
            curr = curr->next;
        }
        
        // Step 2: Monotonic Stack দিয়ে Next Greater বের করা
        int n = nums.size();
        vector<int> result(n, 0); // শুরুতে 0
        stack<int> st; // ইনডেক্স সেভ রাখব
        
        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] < nums[i]) {
                int prevIndex = st.top();
                st.pop();
                result[prevIndex] = nums[i]; // Next Greater সেট করা
            }
            st.push(i);
        }
        
        return result;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    ListNode* head = new ListNode(2);
    head->next = new ListNode(1);
    head->next->next = new ListNode(5);
    
    vector<int> result = sol.nextLargerNodes(head);
    cout << "Next Greater in LL: [ ";
    for (int res : result) cout << res << " ";
    cout << "]" << endl; // Output: [ 5 5 0 ]
    
    return 0;
}





























/*
 * Problem: 1019. Next Greater Node In Linked List (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি Linked List দেওয়া আছে। প্রতিটি নোডের জন্য তার ডানদিকের প্রথম বড় নোডের (Next Greater Element) ভ্যালু বের করতে হবে।
 * 
 * Optimal Approach (Monotonic Stack + Array Conversion):
 * যেহেতু Linked List পেছন থেকে সামনের দিকে (backward) ট্রাভার্স করা যায় না, 
 * তাই সবচেয়ে সহজ উপায় হলো প্রথমে Linked List এর ভ্যালুগুলোকে একটি Array (vector) তে কপি করে নেওয়া।
 * এরপর সাধারণ 'Next Greater Element' এর মতো Monotonic Stack ব্যবহার করে O(n) টাইমে সলভ করা।
 * 
 * Time Complexity: O(n) - একবার লিস্টকে ভেক্টরে নিতে O(n), এরপর স্ট্যাক দিয়ে সলভ করতে O(n)।
 * Space Complexity: O(n) - ভেক্টর এবং স্ট্যাকের জন্য।
 */