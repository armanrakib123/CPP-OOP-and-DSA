#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // C++ এ মিন-হিপ ডিক্লেয়ার করার নিয়ম
        priority_queue<int, vector<int>, greater<int>> minHeap;
        
        for (int num : nums) {
            minHeap.push(num); // হিপে মান যোগ করা
            
            // হিপের সাইজ K এর বেশি হলে সবচেয়ে ছোট উপাদানটি বের করে দেওয়া
            if (minHeap.size() > k) {
                minHeap.pop();
            }
        }
        
        // শেষে হিপের একেবারে ওপরের মানটিই হবে K-তম বড় মান
        return minHeap.top();
    }
};

int main() {
    Solution sol;
    vector<int> nums = {3, 2, 1, 5, 6, 4};
    int k = 2;
    cout << "Kth Largest Element is: " << sol.findKthLargest(nums, k) << endl; 
    // Output: 5
    return 0;
}

































/*
 * Problem: 215. Kth Largest Element in an Array (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে থেকে K-তম সবচেয়ে বড় (Kth largest) উপাদানটি খুঁজে বের করতে হবে। 
 * সাধারণ সর্টিং করলে O(N log N) সময় লাগবে। কিন্তু আমরা মিন-হিপ (Min-Heap) ব্যবহার করে এটি O(N log K) সময়ে সমাধান করতে পারি।
 * 
 * Optimal Approach (Min-Heap):
 * ১. একটি Min-Heap (C++ এ priority_queue <int, vector<int>, greater<int>>) তৈরি করব।
 * ২. অ্যারের প্রতিটি উপাদান হিপে প্রবেশ করাব। 
 * ৩. যখন হিপের সাইজ K এর বেশি হয়ে যাবে, তখন আমরা হিপের টপ (সবচেয়ে ছোট) উপাদানটি পপ (pop) করে দেব। 
 * ৪. এর ফলে হিপে সবসময় শুধু সবচেয়ে বড় K টি উপাদানই থাকবে। 
 * ৫. পুরো অ্যারে প্রসেস করার পর হিপের টপ (top) হবে K-তম সবচেয়ে বড় উপাদান।
 * 
 * Time Complexity: O(N log K) - প্রতিটি উপাদানের জন্য হিপ অপারেশন log K সময় নেয়।
 * Space Complexity: O(K) - হিপের সর্বোচ্চ সাইজ K হবে।
 */