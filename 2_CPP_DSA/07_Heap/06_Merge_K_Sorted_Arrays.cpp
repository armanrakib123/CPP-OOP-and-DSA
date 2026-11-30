#include <iostream>
#include <vector>
#include <queue>

using namespace std;



// হিপের জন্য ডেটা স্ট্রাকচার
struct HeapNode {
    int value;
    int arrayIdx;
    int elementIdx;
    
    HeapNode(int val, int aIdx, int eIdx) : value(val), arrayIdx(aIdx), elementIdx(eIdx) {}
};

// কাস্টম কম্প্যারেটর (Min-Heap)
struct CompareHeapNode {
    bool operator()(const HeapNode& a, const HeapNode& b) {
        return a.value > b.value;
    }
};

class Solution {
public:
    vector<int> mergeKSortedArrays(vector<vector<int>>& arrays) {
        priority_queue<HeapNode, vector<HeapNode>, CompareHeapNode> minHeap;
        
        // প্রতিটি অ্যারের প্রথম উপাদান হিপে পুশ করা
        for (int i = 0; i < arrays.size(); i++) {
            if (!arrays[i].empty()) {
                minHeap.push(HeapNode(arrays[i][0], i, 0));
            }
        }
        
        vector<int> result;
        
        // হিপ থেকে ছোট মানটি বের করা এবং ওই অ্যারের পরবর্তী মান হিপে ঢোকানো
        while (!minHeap.empty()) {
            HeapNode curr = minHeap.top();
            minHeap.pop();
            
            result.push_back(curr.value); // রেজাল্টে যোগ
            
            // যদি ওই অ্যারেতে আরও উপাদান থাকে
            if (curr.elementIdx + 1 < arrays[curr.arrayIdx].size()) {
                minHeap.push(HeapNode(arrays[curr.arrayIdx][curr.elementIdx + 1], curr.arrayIdx, curr.elementIdx + 1));
            }
        }
        
        return result;
    }
};

int main() {
    vector<vector<int>> arrays = {
        {1, 5, 9},
        {2, 3, 7, 10},
        {4, 6, 8}
    };
    
    Solution sol;
    vector<int> merged = sol.mergeKSortedArrays(arrays);
    
    cout << "Merged Array: ";
    for (int num : merged) {
        cout << num << " ";
    }
    cout << endl;
    // Output: 1 2 3 4 5 6 7 8 9 10 
    
    return 0;
}























/*
 * Problem: Merge K Sorted Arrays (Similar to Merge K Sorted Lists)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * K টি সর্টেড অ্যারে দেওয়া আছে। এদের মার্চ করে একটি সর্টেড অ্যারে বানাতে হবে।
 * এটি "Merge K Sorted Lists" এর মতই হুবহু লজিক।
 * পার্থক্য শুধু এখানে আমাদের 노ড (Node) এর বদলে অ্যারের মান এবং এর পজিশন মনে রাখতে হবে।
 * 
 * Optimal Approach (Min-Heap):
 * ১. হিপে আমরা একটি কাস্টম স্ট্রাকচার রাখব যা ৩টি জিনিস ধারণ করবে: 
 *    - `value` (বর্তমান মান)
 *    - `arrayIdx` (কোন অ্যারে থেকে এসেছে)
 *    - `elementIdx` (অ্যারের কোন পজিশনের মান)
 * ২. প্রতিটি অ্যারের প্রথম উপাদানটি হিপে পুশ করব।
 * ৩. হিপ থেকে সবচেয়ে ছোটটি পপ করে রেজাল্টে রাখব এবং সেই অ্যারের পরবর্তী উপাদানটি হিপে পুশ করব।
 * 
 * Time Complexity: O(N log K) - যেখানে N হলো মোট উপাদানের সংখ্যা।
 * Space Complexity: O(K) - হিপের জন্য।
 */