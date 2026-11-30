#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;



struct Node {
    int val;
    int listIdx;
    int elementIdx;
    Node(int v, int l, int e) : val(v), listIdx(l), elementIdx(e) {}
};

struct CompareNode {
    bool operator()(const Node& a, const Node& b) {
        return a.val > b.val;
    }
};

class Solution {
public:
    vector<int> smallestRange(vector<vector<int>>& nums) {
        priority_queue<Node, vector<Node>, CompareNode> minHeap;
        int currentMax = INT_MIN;
        
        // প্রতিটি লিস্টের প্রথম উপাদান হিপে দেওয়া
        for (int i = 0; i < nums.size(); i++) {
            minHeap.push(Node(nums[i][0], i, 0));
            currentMax = max(currentMax, nums[i][0]);
        }
        
        int rangeStart = 0, rangeEnd = INT_MAX;
        
        while (!minHeap.empty()) {
            Node curr = minHeap.top();
            minHeap.pop();
            
            int currentMin = curr.val;
            
            // রেঞ্জ আপডেট করা
            if (currentMax - currentMin < rangeEnd - rangeStart) {
                rangeStart = currentMin;
                rangeEnd = currentMax;
            }
            
            // ওই লিস্টে আরও উপাদান থাকলে হিপে দেওয়া
            if (curr.elementIdx + 1 < nums[curr.listIdx].size()) {
                int nextVal = nums[curr.listIdx][curr.elementIdx + 1];
                minHeap.push(Node(nextVal, curr.listIdx, curr.elementIdx + 1));
                currentMax = max(currentMax, nextVal);
            } else {
                // কোনো একটি লিস্ট শেষ হয়ে গেলে ব্রেক
                break;
            }
        }
        
        return {rangeStart, rangeEnd};
    }
};

int main() {
    vector<vector<int>> nums = {
        {4, 10, 15, 24, 26},
        {0, 9, 12, 20},
        {5, 18, 22, 30}
    };
    
    Solution sol;
    vector<int> res = sol.smallestRange(nums);
    cout << "Smallest Range: [" << res[0] << ", " << res[1] << "]" << endl; 
    // Output: [20, 24]
    
    return 0;
}

























/*
 * Problem: 632. Smallest Range Covering Elements from K Lists (LeetCode Hard) - **FAANG Hard**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * K টি সর্টেড লিস্ট দেওয়া আছে। আমাদের এমন একটি ক্ষুদ্রতম রেঞ্জ [a, b] বের করতে হবে, 
 * যাতে প্রতিটি লিস্ট থেকে কমপক্ষে একটি উপাদান এই রেঞ্জের ভেতরে থাকে।
 * 
 * Optimal Approach (Min-Heap / K-way Merge):
 * ১. এটি `Merge K Sorted Lists` এর কাছাকাছি ধারণা। আমরা একটি Min-Heap নেব।
 * ২. প্রতিটি লিস্টের প্রথম উপাদান হিপে ঢোকাব এবং একইসাথে `currentMax` (এখন পর্যন্ত দেখা সবচেয়ে বড় উপাদান) ট্র্যাক করব।
 * ৩. হিপের টপ (সবচেয়ে ছোট উপাদান `minEl`) এবং `currentMax` মিলে একটি রেঞ্জ `[minEl, currentMax]` তৈরি করে।
 *    আমরা এই রেঞ্জটি আগের সেরা রেঞ্জের সাথে তুলনা করে আপডেট করব।
 * ৪. এরপর যে লিস্ট থেকে `minEl` এসেছিল, সেই লিস্টের পরবর্তী উপাদানটি হিপে পুশ করব এবং `currentMax` আপডেট করব।
 * ৫. যদি কোনো লিস্ট শেষ হয়ে যায়, তার মানে আমরা আর রেঞ্জ তৈরি করতে পারব না যেখানে সব লিস্টের উপাদান থাকবে। তখন লুপ ব্রেক করব।
 * 
 * Time Complexity: O(N log K) - N হলো মোট উপাদানের সংখ্যা, K হলো লিস্টের সংখ্যা।
 * Space Complexity: O(K) - Min-Heap এর সাইজ।
 */