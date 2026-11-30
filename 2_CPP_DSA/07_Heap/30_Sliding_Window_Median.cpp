#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;


class Solution {
public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        vector<double> result;
        priority_queue<int> maxHeap; // smaller half
        priority_queue<int, vector<int>, greater<int>> minHeap; // larger half
        unordered_map<int, int> invalid_count;
        
        // প্রথমে k টি এলিমেন্ট ইনসার্ট করা
        for (int i = 0; i < k; i++) {
            maxHeap.push(nums[i]);
        }
        for (int i = 0; i < k / 2; i++) {
            minHeap.push(maxHeap.top());
            maxHeap.pop();
        }
        
        for (int i = k; i <= nums.size(); i++) {
            // ১. বর্তমান উইন্ডোর মিডিয়ান সেভ করা
            if (k % 2 != 0) {
                result.push_back(maxHeap.top());
            } else {
                result.push_back(((double)maxHeap.top() + (double)minHeap.top()) / 2.0);
            }
            
            if (i == nums.size()) break; // লুপের শেষ
            
            // ২. স্লাইডিং - নতুন এলিমেন্ট যোগ করা এবং পুরোনো বাদ দেওয়া
            int outNum = nums[i - k];
            int inNum = nums[i];
            int balance = 0;
            
            // outNum কোন হিপে আছে তা ট্র্যাক করে ব্যালেন্স আপডেট
            if (outNum <= maxHeap.top()) {
                balance--;
            } else {
                balance++;
            }
            invalid_count[outNum]++; // Lazy removal
            
            // inNum ইনসার্ট করা
            if (!maxHeap.empty() && inNum <= maxHeap.top()) {
                balance++;
                maxHeap.push(inNum);
            } else {
                balance--;
                minHeap.push(inNum);
            }
            
            // ৩. ব্যালেন্স ঠিক করা (maxHeap এর সাইজ minHeap এর সমান বা ১ বেশি হতে হবে)
            if (balance < 0) { // maxHeap ছোট হয়ে গেছে
                maxHeap.push(minHeap.top());
                minHeap.pop();
            } else if (balance > 0) { // maxHeap বড় হয়ে গেছে
                minHeap.push(maxHeap.top());
                maxHeap.pop();
            }
            
            // ৪. Lazy Removal (হিপের টপে যদি রিমুভ করা এলিমেন্ট থাকে তবে পপ করা)
            while (!maxHeap.empty() && invalid_count[maxHeap.top()] > 0) {
                invalid_count[maxHeap.top()]--;
                maxHeap.pop();
            }
            while (!minHeap.empty() && invalid_count[minHeap.top()] > 0) {
                invalid_count[minHeap.top()]--;
                minHeap.pop();
            }
        }
        
        return result;
    }
};

int main() {
    vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;
    
    Solution sol;
    vector<double> res = sol.medianSlidingWindow(nums, k);
    
    cout << "Sliding Window Medians: ";
    for (double x : res) cout << x << " "; 
    cout << endl;
    // Output: 1 -1 -1 3 5 6
    
    return 0;
}





















/*
 * Problem: 480. Sliding Window Median (LeetCode Hard) - **FAANG Hard Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে এবং একটি `k` সাইজের স্লাইডিং উইন্ডো আছে। উইন্ডোটি প্রতিবার ১ ঘর ডানে সরে। 
 * প্রতিটি উইন্ডোর মিডিয়ান (Median) আমাদের একটি রেজাল্ট অ্যারেতে সংরক্ষণ করতে হবে।
 * 
 * Optimal Approach (Two Heaps + Hash Map for lazy removal):
 * এটি "Find Median from Data Stream" এর একটি এক্সটেনশন।
 * ১. ছোট অর্ধেকের জন্য Max-Heap এবং বড় অর্ধেকের জন্য Min-Heap ব্যবহার করব।
 * ২. সমস্যা হলো উইন্ডো সরার সময় পেছনের এলিমেন্ট রিমুভ করতে হবে। 
 *    হিপ থেকে র্যান্ডম এলিমেন্ট রিমুভ করা O(N), যা স্লো।
 * ৩. এর সমাধানের জন্য আমরা "Lazy Removal" টেকনিক (Hash Map) ব্যবহার করব।
 *    আমরা রিমুভ হওয়া এলিমেন্টের কাউন্ট একটি ম্যাপে রাখব। 
 *    যখনই ম্যাপে থাকা কোনো এলিমেন্ট হিপের টপে আসবে, আমরা তাকে পপ করে দেব।
 * ৪. ব্যালেন্স মেইনটেইন করার জন্য একটি `balance` ভ্যারিয়েবল রাখব (পজিটিভ মানে Max-Heap বড়, নেগেটিভ মানে Min-Heap বড়)।
 * 
 * Time Complexity: O(N log K)
 * Space Complexity: O(K)
 */