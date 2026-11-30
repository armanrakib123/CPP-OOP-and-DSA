#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    void wiggleSort(vector<int>& nums) {
        int n = nums.size();
        if (n <= 1) return;
        
        // ১. সর্টিং
        vector<int> sorted(nums);
        sort(sorted.begin(), sorted.end());
        
        // ২. পয়েন্টার সেট করা (পেছন দিক থেকে)
        int mid = (n - 1) / 2; // ছোট মানের শেষ ইনডেক্স
        int right = n - 1;     // বড় মানের শেষ ইনডেক্স
        
        // ৩. Wiggle প্যাটার্নে বসানো
        for (int i = 0; i < n; i++) {
            // জোড় ইনডেক্সে ছোট মান
            if (i % 2 == 0) {
                nums[i] = sorted[mid];
                mid--;
            } 
            // বিজোড় ইনডেক্সে বড় মান
            else {
                nums[i] = sorted[right];
                right--;
            }
        }
    }
};

int main() {
    vector<int> nums = {1, 5, 1, 1, 6, 4};
    
    Solution sol;
    sol.wiggleSort(nums);
    
    cout << "Wiggle Sorted II Array: ";
    for (int num : nums) cout << num << " ";
    cout << endl;
    // Output: 1 6 1 5 1 4 (strict < and >)
    
    return 0;
}























/*
 * Problem: 324. Wiggle Sort II (LeetCode Medium) - **FAANG Sorting Trick**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি আগের প্রবলেমের মতো, কিন্তু এখানে শর্তটি স্ট্রিক্ট (strict):
 * `nums[0] < nums[1] > nums[2] < nums[3]...` (সমান হওয়া যাবে না)।
 * 
 * Optimal Approach (Sorting + Two Pointers Strategy):
 * ১. প্রথমে অ্যারেকে সর্ট করব।
 * ২. অ্যারেকে মাঝখান থেকে দুটি ভাগে ভাগ করব: 
 *    - বাম অর্ধেক (ছোট মানগুলো): `left = mid` থেকে 0 এর দিকে।
 *    - ডান অর্ধেক (বড় মানগুলো): `right = end` থেকে `mid + 1` এর দিকে।
 * ৩. নতুন একটি টেম্পোরারি অ্যারে নেব। 
 * ৪. আমরা জোড় ইনডেক্সগুলোতে (0, 2, 4...) ছোট মানগুলো (বাম অর্ধেক থেকে) বসাব।
 * ৫. বিজোড় ইনডেক্সগুলোতে (1, 3, 5...) বড় মানগুলো (ডান অর্ধেক থেকে) বসাব।
 * ৬. খেয়াল রাখার বিষয়: আমরা `mid` এবং `end` থেকে **পেছন দিকে** আসব। 
 *    কারণ যদি ডুপ্লিকেট মান থাকে (যা সাধারণত মাঝখানে থাকে), 
 *    তারা যেন জোড় এবং বিজোড় ইনডেক্সে পাশাপাশি বসে না যায়, তাই তাদেরকে যতটা সম্ভব দূরে রাখা হয়।
 * ৭. সবশেষে টেম্পোরারি অ্যারে থেকে মূল অ্যারেতে মানগুলো কপি করব।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(N) - টেম্পোরারি অ্যারের জন্য। 
 * (O(1) স্পেসের জন্য Virtual Indexing / Dutch National Flag ব্যবহার করা যায়, তবে সেটি অত্যন্ত কমপ্লেক্স)।
 */