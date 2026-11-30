#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<int> lastIndex(256, -1); // প্রতিটি ক্যারেক্টারের সর্বশেষ ইনডেক্স -1 দিয়ে শুরু
        int maxLength = 0;
        int left = 0;
        
        for (int right = 0; right < s.length(); right++) {
            // যদি ক্যারেক্টারটি আগে দেখা গিয়ে থাকে এবং সেটি বর্তমান উইন্ডোর ভেতরে থাকে
            if (lastIndex[s[right]] >= left) {
                left = lastIndex[s[right]] + 1; // left কে ডুপ্লিকেটের ঠিক পরের ঘরে নিয়ে গেলাম
            }
            
            // বর্তমান ক্যারেক্টারের সর্বশেষ ইনডেক্স আপডেট করছি
            lastIndex[s[right]] = right;
            
            // সর্বোচ্চ সাইজ আপডেট করছি
            maxLength = max(maxLength, right - left + 1);
        }
        
        return maxLength;
    }
};

int main() {
    Solution sol;
    cout << "Longest Substring for 'abcabcbb': " << sol.lengthOfLongestSubstring("abcabcbb") << endl; // Output: 3 (abc)
    return 0;
}


































/*
 * Problem: 3. Longest Substring Without Repeating Characters (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিং দেওয়া আছে। আমাদের এমন সবচেয়ে বড় সাব-স্ট্রিং বের করতে হবে যেখানে কোনো ক্যারেক্টার একাধিকবার (repeat) নেই।
 * 
 * Optimal Approach (Sliding Window):
 * আমরা দুটি পয়েন্টার (left এবং right) দিয়ে একটি "window" তৈরি করব।
 * একটি 256-সাইজের অ্যারে দিয়ে মনে রাখব কোন ক্যারেক্টার সর্বশেষ কত নম্বর ইনডেক্সে দেখেছি।
 * right পয়েন্টার দিয়ে আমরা ডানদিকে এগোব। যদি বর্তমান ক্যারেক্টারটি আগে দেখা গিয়ে থাকে এবং তার ইনডেক্স left এর ডানে বা সমান হয়, 
 * তবে আমরা left পয়েন্টারকে সেই ডুপ্লিকেট ক্যারেক্টারের ঠিক পরের ইনডেক্সে নিয়ে আসব।
 * প্রতি ধাপে উইন্ডোর সাইজ (right - left + 1) এর সর্বোচ্চ মান ট্র্যাক করব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - 256 সাইজের ফিক্সড অ্যারে।
 */