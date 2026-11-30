#include <iostream>

using namespace std;


class Solution {
public:
    int mySqrt(int x) {
        if (x == 0) return 0;
        
        int left = 1;
        int right = x;
        int ans = 0;
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            
            if (mid <= x / mid) {
                ans = mid;       
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        
        return ans;
    }
};

int main() {
    int x1 = 4;
    int x2 = 8;
    
    Solution sol;
    cout << "Sqrt(" << x1 << ") = " << sol.mySqrt(x1) << endl; // Output: 2
    cout << "Sqrt(" << x2 << ") = " << sol.mySqrt(x2) << endl; // Output: 2 (Floor value of 2.82842...)
    
    return 0;
}






















/*
 * Problem: 69. Sqrt(x) (LeetCode Easy) - **FAANG Math & Binary Search**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি নন-নেগেটিভ ইন্টিজার `x` দেওয়া আছে। এর বর্গমূল (square root) বের করতে হবে।
 * যেহেতু রিটার্ন টাইপ ইন্টিজার, তাই ভগ্নাংশ বাদ দিয়ে শুধুমাত্র পূর্ণসংখ্যা অংশটি (floor value) রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Binary Search):
 * ১. `x` এর বর্গমূল অবশ্যই `0` থেকে `x` এর মধ্যে হবে।
 * ২. `left = 1`, `right = x` ধরে বাইনারি সার্চ চালাব। (x=0 হলে আগেই 0 রিটার্ন করব)।
 * ৩. `mid = left + (right - left) / 2`।
 * ৪. ওভারফ্লো এড়াতে `mid * mid <= x` চেক করার বদলে `mid <= x / mid` চেক করা অনেক বেশি নিরাপদ। 
 *    (অথবা `long long` ব্যবহার করা যায়)।
 * ৫. যদি `mid <= x / mid` হয়, তার মানে `mid` একটি সম্ভাব্য উত্তর। আমরা এটি সেভ করে ডানে আরও বড় উত্তর খুঁজব (`left = mid + 1`)।
 * ৬. যদি `mid > x / mid` হয়, তার মানে `mid` বড় হয়ে গেছে, তাই বামে খুঁজব (`right = mid - 1`)।
 * ৭. লুপ ভাঙার পর `ans` বা `right` পয়েন্টারটি ফ্লোর ভ্যালুকে নির্দেশ করবে।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */