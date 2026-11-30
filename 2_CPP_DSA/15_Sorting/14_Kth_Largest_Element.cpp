#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // Min-Heap (ছোট উপাদানটি রুটে থাকে)
        priority_queue<int, vector<int>, greater<int>> minHeap;
        
        for (int num : nums) {
            minHeap.push(num);
            
            // হিপের সাইজ k এর চেয়ে বেশি হলে, রুট (সবচেয়ে ছোট) বের করে দাও
            if (minHeap.size() > k) {
                minHeap.pop();
            }
        }
        
        // লুপ শেষে হিপে k টি বড় উপাদান থাকবে, আর তাদের মধ্যে সবচেয়ে ছোটটি (অর্থাৎ K-তম বড়) রুটে থাকবে
        return minHeap.top();
    }
};

int main() {
    vector<int> nums = {3, 2, 1, 5, 6, 4};
    int k = 2;
    
    Solution sol;
    cout << "The " << k << "th largest element is: " << sol.findKthLargest(nums, k) << endl; 
    // Output: 5
    
    return 0;
}



























/*
 * Problem: 215. Kth Largest Element in an Array (LeetCode Medium) - **FAANG Heap/QuickSelect**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি আনসর্টেড অ্যারে থেকে K-তম বড় উপাদানটি বের করতে হবে।
 * 
 * Optimal Approach 1 (Min-Heap): 
 * `k` সাইজের একটি Min-Heap (Priority Queue) মেইনটেইন করব। 
 * এতে সব সময় `k` টি বড় উপাদান থাকবে এবং তাদের মধ্যে সবচেয়ে ছোটটি রুটে থাকবে। 
 * শেষে রুট রিটার্ন করব। (Time: O(N log K))
 * 
 * Optimal Approach 2 (QuickSelect): 
 * এটি QuickSort এর মতই। আমরা Partition ফাংশন কল করব। 
 * Partition এর পর পিভট তার সঠিক ইনডেক্স `pi` তে বসবে। 
 * যদি `pi == n - k` হয়, তবে এটিই K-তম বড় উপাদান।
 * (Time: Average O(N), Worst O(N^2))
 * 
 * এখানে আমরা Min-Heap অ্যাপোচটি ইমপ্লিমেন্ট করছি যা সবচেয়ে রিলায়েবল।
 */