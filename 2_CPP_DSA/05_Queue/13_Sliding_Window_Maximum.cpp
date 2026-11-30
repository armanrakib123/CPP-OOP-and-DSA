#include <iostream>
#include <vector>
#include <deque>

using namespace std;


class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        vector<int> result;
        deque<int> dq; // Monotonic decreasing Deque (stores indices)
        
        for (int i = 0; i < nums.size(); i++) {
            // ১. উইন্ডোর বাইরের পুরনো এলিমেন্ট মুছে ফেলা
            if (!dq.empty() && dq.front() == i - k) {
                dq.pop_front();
            }
            
            // ২. বর্তমান এলিমেন্টের চেয়ে ছোট সব এলিমেন্ট পেছন থেকে মুছে ফেলা
            while (!dq.empty() && nums[dq.back()] <= nums[i]) {
                dq.pop_back();
            }
            
            // ৩. বর্তমান এলিমেন্টের ইনডেক্স পুশ করা
            dq.push_back(i);
            
            // ৪. উইন্ডো সাইজ k হলে, ম্যাক্সিমাম ভ্যালুটি রেজাল্টে যোগ করা
            if (i >= k - 1) {
                result.push_back(nums[dq.front()]);
            }
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {1,3,-1,-3,5,3,6,7};
    int k = 3;
    vector<int> res = sol.maxSlidingWindow(nums, k);
    
    cout << "Sliding Window Max: ";
    for (int val : res) cout << val << " ";
    // Output: 3 3 5 5 6 7
    
    return 0;
}























/*
 * Problem: 239. Sliding Window Maximum (LeetCode Hard) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে এবং একটি ফিক্সড উইন্ডো সাইজ k দেওয়া আছে। 
 * উইন্ডোটি অ্যারের বাম থেকে ডানে স্লাইড করবে। প্রতিটি উইন্ডোর জন্য সর্বোচ্চ (Maximum) ভ্যালুটি বের করতে হবে।
 * 
 * Optimal Approach (Monotonic Deque): O(N) Time
 * এটি Deque (Double Ended Queue) এর একটি ক্ল্যাসিক এবং অত্যন্ত গুরুত্বপূর্ণ প্রবলেম।
 * আমরা Deque তে অ্যারের ইনডেক্স সেভ রাখব।
 * Deque টি হবে Monotonic Decreasing, অর্থাৎ Deque এর সামনে (front) সবসময় উইন্ডোর সবচেয়ে বড় এলিমেন্টটি থাকবে।
 * 
 * রুলস:
 * ১. উইন্ডোর বাইরের পুরনো এলিমেন্টগুলো Deque এর front থেকে মুছে ফেলব (`i - k` এর বাইরের ইনডেক্স)।
 * ২. নতুন এলিমেন্ট ঢোকানোর সময়, Deque এর পেছন (back) থেকে এমন সব এলিমেন্ট মুছে ফেলব যারা নতুন এলিমেন্টের চেয়ে ছোট। 
 *    কারণ তারা আর কখনোই ম্যাক্সিমাম হতে পারবেবিধা পাবে না।
 * ৩. নতুন এলিমেন্টের ইনডেক্স Deque এর পেছনে (back) পুশ করব।
 * ৪. যখনই উইন্ডো সাইজ k তে পৌঁছাবে, আমরা Deque এর front থেকে ম্যাক্সিমাম ভ্যালুটি রেজাল্টে সেভ করব।
 * 
 * Time Complexity: O(N) - প্রতিটি এলিমেন্ট সর্বোচ্চ একবার পুশ এবং পপ হয়।
 * Space Complexity: O(K) - Deque এর সাইজ সর্বোচ্চ k হতে পারে।
 */