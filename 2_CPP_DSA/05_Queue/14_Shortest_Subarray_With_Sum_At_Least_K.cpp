#include <iostream>
#include <vector>
#include <deque>

using namespace std;


class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        // Prefix Sum অ্যারে তৈরি (long long ব্যবহার করছি ওভারফ্লো এড়াতে)
        vector<long long> prefixSum(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefixSum[i + 1] = prefixSum[i] + nums[i];
        }
        
        int shortestLength = n + 1; // ইনফিনিটি বোঝাতে
        deque<int> dq; // 인ডেক্স রাখবে
        
        for (int i = 0; i <= n; i++) {
            // ১. ভ্যালিড সাব-অ্যারে পাওয়া গেলে
            while (!dq.empty() && prefixSum[i] - prefixSum[dq.front()] >= k) {
                shortestLength = min(shortestLength, i - dq.front());
                dq.pop_front();
            }
            
            // ২. Monotonic Increasing অর্ডার মেইনটেইন করা
            while (!dq.empty() && prefixSum[i] <= prefixSum[dq.back()]) {
                dq.pop_back();
            }
            
            dq.push_back(i);
        }
        
        return shortestLength <= n ? shortestLength : -1;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {2, -1, 2};
    int k = 3;
    cout << "Shortest Subarray Length: " << sol.shortestSubarray(nums, k) << endl; // Output: 3
    return 0;
}

























/*
 * Problem: 862. Shortest Subarray with Sum at Least K (LeetCode Hard)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে `nums` এবং একটি ইন্টিজার `k` দেওয়া আছে। আমাদের এমন একটি সবচেয়ে ছোট (shortest) সাব-অ্যারে খুঁজে বের করতে হবে 
 * যার যোগফল অন্তত `k` এর সমান বা বেশি।
 * যেহেতু অ্যারেতে নেগেটিভ ভ্যালু থাকতে পারে, তাই সাধারণ Sliding Window বা Two Pointer কাজ করবে না।
 * 
 * Optimal Approach (Prefix Sum + Monotonic Deque):
 * প্রথমে আমরা একটি Prefix Sum অ্যারে বানাব।
 * এরপর একটি Deque ব্যবহার করব যাতে ইনডেক্সগুলো এমনভাবে সেভ থাকে যেন তাদের Prefix Sum ইনক্রিজিং (Increasing) অর্ডারে থাকে।
 * ১. বর্তমান Prefix Sum থেকে Deque এর front এর Prefix Sum বিয়োগ করলে যদি >= k হয়, 
 *    তার মানে আমরা একটি ভ্যালিড সাব-অ্যারে পেয়েছি। তখন আমরা লেন্থ হিসাব করে আপডেট করব এবং front পপ করব (কারণ আমরা সবচেয়ে ছোট লেন্থ খুঁজছি, তাই এই front দিয়ে আর ভালো কিছু পাওয়া যাবে না)।
 * ২. Deque এর back এ থাকা Prefix Sum গুলো যদি বর্তমান Prefix Sum এর চেয়ে বড় হয়, 
 *    তবে তাদের পপ করে দেব। কারণ বড় ভ্যালু রাখলে বিয়োগফল ছোট হবে, যা আমাদের দরকার নেই।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */