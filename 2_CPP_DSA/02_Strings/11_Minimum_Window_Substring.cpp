#include <iostream>
#include <string>
#include <vector>
#include <climits>

using namespace std;


class Solution {
public:
    string minWindow(string s, string t) {
        vector<int> map(128, 0);
        for (char c : t) map[c]++;
        
        int count = t.length(); // কতগুলো ক্যারেক্টার মেলাতে হবে
        int left = 0, right = 0;
        int minLen = INT_MAX, minStart = 0;
        
        while (right < s.length()) {
            if (map[s[right]] > 0) {
                count--; // একটি প্রয়োজনীয় ক্যারেক্টার পেলাম
            }
            map[s[right]]--;
            right++;
            
            // যখন সব ক্যারেক্টার মিলে গেছে, উইন্ডো ছোট করার চেষ্টা করি
            while (count == 0) {
                if (right - left < minLen) {
                    minLen = right - left;
                    minStart = left;
                }
                
                map[s[left]]++;
                if (map[s[left]] > 0) {
                    count++; // প্রয়োজনীয় ক্যারেক্টার বাদ পড়ে গেল
                }
                left++;
            }
        }
        
        return minLen == INT_MAX ? "" : s.substr(minStart, minLen);
    }
};

int main() {
    Solution sol;
    cout << "Min Window: " << sol.minWindow("ADOBECODEBANC", "ABC") << endl; // Output: "BANC"
    return 0;
}



































/*
 * Problem: 76. Minimum Window Substring (LeetCode Hard)
 * 
 * Approach & Intuition:
 * দুটি স্ট্রিং s এবং t দেওয়া আছে। s এর মধ্যে সবচেয়ে ছোট সাব-স্ট্রিং বের করতে হবে যার মধ্যে t এর সব ক্যারেক্টার আছে।
 * 
 * Optimal Approach (Sliding Window):
 * আমরা t এর ক্যারেক্টার ফ্রিকোয়েন্সি একটি ম্যাপে (অ্যারে) রাখব।
 * s এর ওপর একটি উইন্ডো চালাব (left এবং right পয়েন্টার দিয়ে)।
 * right পয়েন্টার দিয়ে উইন্ডো বড় করব যতক্ষণ না উইন্ডোর ভেতর t এর সব ক্যারেক্টার থাকে।
 * সব ক্যারেক্টার পাওয়া গেলে, আমরা left পয়েন্টার দিয়ে উইন্ডো ছোট করার চেষ্টা করব (যতক্ষণ না প্রয়োজনীয় ক্যারেক্টার হারিয়ে যায়)।
 * এর মধ্যে আমরা সবচেয়ে ছোট উইন্ডোর সাইজ মনে রাখব।
 * 
 * Time Complexity: O(m + n) - যেখানে m এবং n হলো s এবং t এর দৈর্ঘ্য।
 * Space Complexity: O(1) - 128 সাইজের (ASCII) ফিক্সড অ্যারে।
 */