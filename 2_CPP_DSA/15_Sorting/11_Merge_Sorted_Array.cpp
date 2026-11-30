#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int p1 = m - 1;
        int p2 = n - 1;
        int p = m + n - 1;
        
        while (p1 >= 0 && p2 >= 0) {
            if (nums1[p1] > nums2[p2]) {
                nums1[p] = nums1[p1];
                p1--;
            } else {
                nums1[p] = nums2[p2];
                p2--;
            }
            p--;
        }
        
        // যদি nums2 তে কিছু বাকি থাকে
        while (p2 >= 0) {
            nums1[p] = nums2[p2];
            p2--;
            p--;
        }
    }
};

int main() {
    vector<int> nums1 = {1, 2, 3, 0, 0, 0};
    int m = 3;
    vector<int> nums2 = {2, 5, 6};
    int n = 3;
    
    Solution sol;
    sol.merge(nums1, m, nums2, n);
    
    cout << "Merged Array: ";
    for (int num : nums1) cout << num << " ";
    cout << endl;
    // Output: 1 2 2 3 5 6
    
    return 0;
}





















/*
 * Problem: 88. Merge Sorted Array (LeetCode Easy) - **FAANG Two Pointers**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি সর্টেড অ্যারে `nums1` এবং `nums2` দেওয়া আছে। 
 * `nums1` এর সাইজ `m + n`, যেখানে প্রথম `m` টি উপাদান হলো আসল মান এবং শেষের `n` টি হলো 0 (ফাঁকা জায়গা)।
 * `nums2` এর সাইজ `n`। 
 * আপনাকে `nums2` কে `nums1` এর সাথে মার্জ করে একটি সর্টেড অ্যারে বানাতে হবে।
 * 
 * Optimal Approach (Three Pointers from the Back):
 * ১. যেহেতু `nums1` এর শেষে ফাঁকা জায়গা আছে, তাই আমরা পেছন থেকে (backwards) মার্জ করা শুরু করব। 
 *    (সামনে থেকে করলে উপাদান শিফট করার ঝামেলা হবে)।
 * ২. ৩টি পয়েন্টার নেব:
 *    - `p1 = m - 1` (nums1 এর আসল মানের শেষ ইনডেক্স)
 *    - `p2 = n - 1` (nums2 এর শেষ ইনডেক্স)
 *    - `p = m + n - 1` (nums1 এর একদম শেষের ফাঁকা জায়গার ইনডেক্স)
 * ৩. `nums1[p1]` এবং `nums2[p2]` এর মধ্যে যেটি বড়, সেটি `nums1[p]` তে বসাব এবং পয়েন্টারগুলো কমাব।
 * ৪. যদি `nums2` এ উপাদান বাকি থাকে (p2 >= 0), তবে সেগুলো `nums1` এ বসিয়ে দেব। 
 *    (`nums1` এ বাকি থাকলে কিছু করার দরকার নেই, কারণ তারা আগে থেকেই সঠিক জায়গায় আছে)।
 * 
 * Time Complexity: O(m + n)
 * Space Complexity: O(1) (In-place)
 */