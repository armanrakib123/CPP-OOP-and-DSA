#include <iostream>
#include <vector>
#include <limits.h>

using namespace std;


class Solution {
public:
    int thirdMax(vector<int>& nums) {
        // long long ব্যবহার করছি যাতে INT_MIN এর সমস্যা এড়ানো যায়
        long long firstMax = LONG_MIN;
        long long secondMax = LONG_MIN;
        long long thirdMax = LONG_MIN;
        
        for (int num : nums) {
            // ডুপ্লিকেট এড়িয়ে যাচ্ছি
            if (num == firstMax || num == secondMax || num == thirdMax) continue;
            
            if (num > firstMax) {
                thirdMax = secondMax;
                secondMax = firstMax;
                firstMax = num;
            } 
            else if (num > secondMax) {
                thirdMax = secondMax;
                secondMax = num;
            } 
            else if (num > thirdMax) {
                thirdMax = num;
            }
        }
        
        // যদি thirdMax আপডেট না হয়ে থাকে (অর্থাৎ ৩টি distinct সংখ্যা নেই), তবে firstMax রিটার্ন করি
        if (thirdMax == LONG_MIN) {
            return firstMax;
        }
        
        return thirdMax;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {2, 2, 3, 1};
    
    int result = sol.thirdMax(nums);
    cout << "Third Maximum Number: " << result << endl; // Output: 1
    
    return 0;
}




















/*
 * Problem: 414. Third Maximum Number (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি অ্যারে থেকে ৩য় সর্বোচ্চ (third distinct maximum) সংখ্যাটি বের করতে হবে।
 * যদি ৩য় সর্বোচ্চ সংখ্যা না থাকে, তবে সর্বোচ্চ সংখ্যাটি রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Three Pointers/Variables):
 * আমরা তিনটি ভেরিয়েবল (firstMax, secondMax, thirdMax) নেব। 
 * এদের প্রাথমিক মান হিসেবে লজিক্যালি সবচেয়ে ছোট মান (যেমন LONG_MIN) সেট করব।
 * অ্যারে ট্রাভার্স করার সময়:
 * - যদি সংখ্যাটি firstMax এর চেয়ে বড় হয়, তবে thirdMax এবং secondMax কে আপডেট করে firstMax কে নতুন মান দেব।
 * - যদি সংখ্যাটি firstMax এর চেয়ে ছোট কিন্তু secondMax এর চেয়ে বড় হয়, তবে thirdMax কে আপডেট করে secondMax কে নতুন মান দেব।
 * - যদি সংখ্যাটি secondMax এর চেয়ে ছোট কিন্তু thirdMax এর চেয়ে বড় হয়, তবে thirdMax কে নতুন মান দেব।
 * - ডুপ্লিকেট সংখ্যাগুলো এড়িয়ে যাব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - ইন-প্লেস সমাধান।
 */