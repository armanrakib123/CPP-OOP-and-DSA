#include <iostream>
#include <string>
#include <vector>

using namespace std;


class Solution {
public:
    int firstUniqChar(string s) {
        vector<int> count(26, 0);
        
        // প্রথম পাস: প্রতিটি ক্যারেক্টারের ফ্রিকোয়েন্সি গণনা
        for (char c : s) {
            count[c - 'a']++;
        }
        
        // দ্বিতীয় পাস: প্রথম ইউনিক ক্যারেক্টার খোঁজা
        for (int i = 0; i < s.length(); i++) {
            if (count[s[i] - 'a'] == 1) {
                return i;
            }
        }
        
        return -1; // কোনো ইউনিক ক্যারেক্টার না থাকলে
    }
};

int main() {
    Solution sol;
    cout << "First Unique in 'leetcode': " << sol.firstUniqChar("leetcode") << endl; // Output: 0 (l)
    return 0;
}





































/*
 * Problem: 387. First Unique Character in a String (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিং দেওয়া আছে। আমাদের এমন প্রথম ক্যারেক্টারের ইনডেক্স বের করতে হবে যা স্ট্রিংয়ে মাত্র একবারই আছে।
 * 
 * Optimal Approach (Frequency Array):
 * আমরা ২৬ সাইজের একটি integer array নিয়ে স্ট্রিংয়ের প্রতিটি ক্যারেক্টারের ফ্রিকোয়েন্সি (কতবার আছে) বের করব।
 * এরপর আবার স্ট্রিংটি প্রথম থেকে ট্রাভার্স করব। যে ক্যারেক্টারের ফ্রিকোয়েন্সি 1 পাব, সেটিই আমাদের উত্তর।
 * 
 * Time Complexity: O(n) - স্ট্রিংটি দুবার ট্রাভার্স করা হয়েছে।
 * Space Complexity: O(1) - ২৬ সাইজের ফিক্সড অ্যারে।
 */