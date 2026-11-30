#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int minPatches(vector<int>& nums, int n) {
        long long miss = 1; // আমরা যেটা বানাতে চাই
        int patches = 0;
        int i = 0;
        
        while (miss <= n) {
            // যদি অ্যারে থেকে সংখ্যাটি ব্যবহার করা যায়
            if (i < nums.size() && nums[i] <= miss) {
                miss += nums[i]; // রেঞ্জ বৃদ্ধি পেল
                i++;
            } 
            // যদি ব্যবহার করা না যায়, তবে আমাদের patch করতে হবে
            else {
                miss += miss; // miss কেই যোগ করলাম, তাই রেঞ্জ ডাবল হলো
                patches++;
            }
        }
        
        return patches;
    }
};

int main() {
    vector<int> nums = {1, 3};
    int n = 6;
    
    Solution sol;
    cout << "Min Patches: " << sol.minPatches(nums, n) << endl; 
    // Output: 1 (Add 2 to the array to get [1, 2, 3], which can form all sums up to 6)
    
    return 0;
}





















/*
 * Problem: 330. Patching Array (LeetCode Hard) - **FAANG Mathematical Greedy**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সর্টেড অ্যারে `nums` এবং একটি টার্গেট `n` দেওয়া আছে। 
 * আপনাকে অ্যারেতে কিছু নতুন সংখ্যা যোগ করতে হবে (patch) যেন 
 * `[1, n]` রেঞ্জের যেকোনো সংখ্যা অ্যারের উপাদানগুলোর যোগফল দিয়ে তৈরি করা যায়। 
 * সর্বনিম্ন কয়টি সংখ্যা যোগ করতে হবে?
 * 
 * Optimal Approach (Greedy Range Expansion):
 * এটি একটি অসাধারণ গাণিতিক লজিক!
 * ধরি, আমরা এখন পর্যন্ত `[1, miss - 1]` রেঞ্জের সব সংখ্যা বানাতে পারি। 
 * অর্থাৎ আমাদের পরবর্তী টার্গেট (যেটা আমরা বানাতে পারি না) হলো `miss`। শুরুতে `miss = 1`।
 * 
 * ১. যদি আমরা অ্যারে থেকে একটি সংখ্যা `num <= miss` পাই, 
 *    তবে এটি ব্যবহার করে আমাদের রেঞ্জ বেড়ে যাবে। নতুন রেঞ্জ হবে `[1, miss - 1 + num]`।
 *    অর্থাৎ নতুন টার্গেট `miss = miss + num`।
 * 
 * ২. কিন্তু যদি অ্যারের সংখ্যাটি `miss` এর চেয়ে বড় হয় (বা অ্যারে শেষ হয়ে যায়), 
 *    তার মানে আমরা `miss` সংখ্যাটিকে বানাতে পারছি না! 
 *    তখন আমাদের একটি সংখ্যা যোগ (patch) করতে হবে। সবচেয়ে বড় কোন সংখ্যা যোগ করলে সবচেয়ে লাভ? 
 *    উত্তর: ঠিক `miss` কেই যোগ করব (Greedy choice)। 
 *    এটি যোগ করলে আমাদের রেঞ্জ ডাবল হয়ে যাবে: `miss = miss + miss` বা `miss *= 2`। 
 *    এবং `patches` 1 বাড়িয়ে দেব।
 * 
 * Time Complexity: O(M + log N) - M হলো অ্যারের সাইজ, log N হলো ডাবল করার জন্য।
 * Space Complexity: O(1)
 */