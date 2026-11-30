#include <iostream>
#include <string>
#include <algorithm>

using namespace std;



class Solution {
public:
    string reverseWords(string s) {
        // Step 1: Reverse the entire string
        reverse(s.begin(), s.end());
        
        int n = s.length();
        int idx = 0; // নতুন স্ট্রিং তৈরি করার জন্য পয়েন্টার
        
        for (int start = 0; start < n; ++start) {
            if (s[start] != ' ') { // একটি শব্দ পেয়েছি
                if (idx != 0) s[idx++] = ' '; // শব্দের মাঝে একটি স্পেস যোগ করছি
                
                int end = start;
                // শব্দের শেষ পর্যন্ত যাচ্ছি এবং নতুন ইনডেক্সে বসাচ্ছি
                while (end < n && s[end] != ' ') {
                    s[idx++] = s[end++];
                }
                
                // Step 2: শব্দটিকে রিভার্স করছি
                reverse(s.begin() + idx - (end - start), s.begin() + idx);
                
                start = end; // start পয়েন্টারকে শব্দের শেষে নিয়ে যাচ্ছি
            }
        }
        
        // Step 3: অতিরিক্ত স্পেস কেটে ফেলছি
        s.erase(s.begin() + idx, s.end());
        return s;
    }
};

int main() {
    Solution sol;
    string s = "  hello world  ";
    cout << "Reversed Words: \"" << sol.reverseWords(s) << "\"" << endl; // Output: "world hello"
    return 0;
}





































/*
 * Problem: 151. Reverse Words in a String (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিংয়ে থাকা শব্দগুলোকে (words) উল্টো ক্রমে সাজাতে হবে। 
 * একাধিক স্পেস থাকলে তা কমিয়ে একটি স্পেসে আনতে হবে এবং স্ট্রিংয়ের আগে বা পিছে কোনো স্পেস রাখা যাবে না।
 * 
 * Optimal Approach (In-place O(1) Space using Two Pointers):
 * ১. প্রথমে পুরো স্ট্রিংটিকে রিভার্স করব।
 * ২. এরপর প্রতিটি শব্দকে আলাদাভাবে রিভার্স করব।
 * ৩. সবশেষে অতিরিক্ত স্পেসগুলো (leading, trailing, and multiple spaces) মুছে ফেলব (in-place shift করে)।
 * 
 * Time Complexity: O(n) - স্ট্রিংটি কয়েকবার ট্রাভার্স করা হচ্ছে, যা লিনিয়ার।
 * Space Complexity: O(1) - আমরা ইন-প্লেস সমাধান করছি (স্ট্রিং মিউটেবল হলে)।
 */