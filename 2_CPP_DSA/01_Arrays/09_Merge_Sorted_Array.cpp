#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int p1 = m - 1; // nums1 এর মূল উপাদানের শেষ ইনডেক্স
        int p2 = n - 1; // nums2 এর শেষ ইনডেক্স
        int p = m + n - 1; // সম্পূর্ণ nums1 এর শেষ ইনডেক্স
        
        // যতক্ষণ p1 এবং p2 দুটোতেই উপাদান আছে
        while (p1 >= 0 && p2 >= 0) {
            // যদি nums1 এর মান বড় হয়, তবে তাকে শেষে বসাই
            if (nums1[p1] > nums2[p2]) {
                nums1[p] = nums1[p1];
                p1--;
            } 
            // অন্যথায় nums2 এর মান শেষে বসাই
            else {
                nums1[p] = nums2[p2];
                p2--;
            }
            p--; // প্রতিবার বসানোর পর p এক ঘর কমাব
        }
        
        // যদি nums2 তে এখনো কোনো উপাদান বাকি থাকে (nums1 এর বাকি থাকলে সমস্যা নেই, কারণ সেগুলো আগে থেকেই সঠিক জায়গায় আছে)
        while (p2 >= 0) {
            nums1[p] = nums2[p2];
            p2--;
            p--;
        }
    }
};

int main() {
    Solution sol;
    vector<int> nums1 = {1, 2, 3, 0, 0, 0};
    int m = 3;
    vector<int> nums2 = {2, 5, 6};
    int n = 3;
    
    sol.merge(nums1, m, nums2, n);
    
    cout << "Merged Array: [";
    for (int i = 0; i < nums1.size(); i++) {
        cout << nums1[i] << (i == nums1.size() - 1 ? "" : ", ");
    }
    cout << "]" << endl; // Output: [1, 2, 2, 3, 5, 6]
    
    return 0;
}

























/*
 * Problem: 88. Merge Sorted Array (LeetCode Easy)
 * 
 * Approach & Intuition:
 * দুটি সর্টেড (sorted) অ্যারে nums1 এবং nums2 দেওয়া আছে। 
 * আমাদের nums2 কে nums1 এর সাথে মার্জ (merge) করতে হবে, যাতে সম্পূর্ণ nums1 একটি সর্টেড অ্যারে হয়।
 * nums1 এ শেষে পর্যাপ্ত 0 (শুন্য) দেওয়া আছে যাতে nums2 এর মানগুলো সেখানে বসানো যায়।
 * 
 * Optimal Approach (Three Pointers, Back to Front):
 * যদি আমরা শুরু থেকে মার্জ করতে যাই, তবে nums1 এর ডেটা মুছে (overwrite) যেতে পারে।
 * তাই আমরা শেষ থেকে কাজ শুরু করব। 
 * p1 নির্দেশ করবে nums1 এর আসল ডেটার শেষ ইনডেক্স।
 * p2 নির্দেশ করবে nums2 এর শেষ ইনডেক্স।
 * p নির্দেশ করবে মার্জ করার পর nums1 এর শেষ ইনডেক্স।
 * আমরা পিছন থেকে বড় মানগুলো বেছে নিয়ে nums1 এর শেষে বসাতে থাকব।
 * 
 * Time Complexity: O(m + n) - দুটি অ্যারে একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - ইন-প্লেস সমাধান।
 */