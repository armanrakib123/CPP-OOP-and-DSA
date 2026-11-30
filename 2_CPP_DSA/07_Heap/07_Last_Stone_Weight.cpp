#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        // C++ এ priority_queue ডিফল্টভাবেই Max-Heap
        priority_queue<int> maxHeap(stones.begin(), stones.end());
        
        while (maxHeap.size() > 1) {
            // সবচেয়ে বড় দুটি বের করা
            int stone1 = maxHeap.top();
            maxHeap.pop();
            
            int stone2 = maxHeap.top();
            maxHeap.pop();
            
            // যদি অসমান হয়, তবে পার্থক্য হিপে দেওয়া
            if (stone1 != stone2) {
                maxHeap.push(stone1 - stone2);
            }
        }
        
        // হিপ খালি থাকলে 0, নয়তো একমাত্র পাথরের ওজন
        return maxHeap.empty() ? 0 : maxHeap.top();
    }
};

int main() {
    Solution sol;
    vector<int> stones = {2, 7, 4, 1, 8, 1};
    cout << "Last Stone Weight: " << sol.lastStoneWeight(stones) << endl; 
    // Output: 1
    // (8,7)->1, (4,2)->2, stones = [1,1,2,1]
    // (2,1)->1, stones = [1,1,1]
    // (1,1)->0, stones = [1] -> Answer: 1
    return 0;
}























/*
 * Problem: 1046. Last Stone Weight (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের কাছে বেশ কয়েকটি পাথর আছে, যাদের ওজন দেওয়া আছে। 
 * প্রতিবার সবচেয়ে ভারী দুটি পাথর (সবচেয়ে বেশি ওজনের) নিয়ে একে অপরের সাথে ধাক্কা লাগাতে হবে।
 * - যদি ওজন সমান হয়, দুটিই ধ্বংস হয়ে যাবে।
 * - যদি অসমান হয়, ছোটটি ধ্বংস হবে এবং বড়টির নতুন ওজন হবে `বড় - ছোট`।
 * সবশেষে কয়টি পাথর অবশিষ্ট থাকবে (বা যদি ১টি থাকে, তার ওজন কত) তা বের করতে হবে।
 * 
 * Optimal Approach (Max-Heap):
 * যেহেতু আমাদের বারবার "সবচেয়ে বড় দুটি" মান দরকার, এটি Max-Heap এর পারফেক্ট ইউজকেস।
 * ১. সব পাথরগুলো Max-Heap এ পুশ করব। 
 * ২. যতক্ষণ হিপে ১টির বেশি পাথর থাকবে:
 *    - প্রথম ও দ্বিতীয় ভারী পাথর (top) পপ করব।
 *    - তাদের পার্থক্য বের করে যদি ০ না হয়, তবে পার্থক্যটি আবার হিপে পুশ করব।
 * ৩. সবশেষে হিপ খালি হলে 0, না হলে হিপের টপ এলিমেন্টটি উত্তর হবে।
 * 
 * Time Complexity: O(N log N) - প্রতিটি হিপ ইনসার্ট এবং ডিলিট O(log N) সময় নেয়।
 * Space Complexity: O(N) - হিপের সাইজ।
 */