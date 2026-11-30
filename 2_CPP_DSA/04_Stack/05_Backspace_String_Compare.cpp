#include <iostream>
#include <string>
#include <stack>

using namespace std;

class Solution {
public:
    // Helper function to process the string using Stack logic
    string processString(string str) {
        string result = ""; // স্ট্রিংকেই স্ট্যাক হিসেবে ব্যবহার করছি C++ এ
        for (char c : str) {
            if (c == '#') {
                if (!result.empty()) {
                    result.pop_back(); // Backspace: আগের ক্যারেক্টার মুছে ফেলা
                }
            } else {
                result.push_back(c); // সাধারণ ক্যারেক্টার যোগ করা
            }
        }
        return result;
    }

    bool backspaceCompare(string s, string t) {
        // দুটি স্ট্রিং প্রসেস করার পর সমান কি না তা চেক করা
        return processString(s) == processString(t);
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    
    string s1 = "ab#c", t1 = "ad#c";
    cout << "Compare 'ab#c' and 'ad#c': " << (sol.backspaceCompare(s1, t1) ? "True" : "False") << endl; // True
    
    string s2 = "ab##", t2 = "c#d#";
    cout << "Compare 'ab##' and 'c#d#': " << (sol.backspaceCompare(s2, t2) ? "True" : "False") << endl; // True
    
    string s3 = "a#c", t3 = "b";
    cout << "Compare 'a#c' and 'b': " << (sol.backspaceCompare(s3, t3) ? "True" : "False") << endl; // False
    
    return 0;
}























/*
 * Problem: 844. Backspace String Compare (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং s এবং t দেওয়া আছে। '#' ক্যারেক্টারটি হলো কীবোর্ডের Backspace এর মতো কাজ করে, অর্থাৎ এটি তার আগের ক্যারেক্টারটি মুছে ফেলে।
 * ব্যাকস্পেস এপ্লাই করার পর দুটি স্ট্রিং সমান কি না তা আমাদের চেক করতে হবে।
 * 
 * Optimal Approach 1 (Using Stack): O(N) Time, O(N) Space
 * স্ট্যাক ব্যবহার করে খুব সহজেই এটি করা যায়। সাধারণ ক্যারেক্টার পেলে পুশ করব, '#' পেলে পপ করব। সবশেষে দুটি স্ট্যাক তুলনা করব।
 * 
 * Optimal Approach 2 (Two Pointers): O(N) Time, O(1) Space (Highly asked in FAANG)
 * আমরা স্ট্রিংয়ের শেষ দিক থেকে শুরু করব। একটি `skip` ভ্যারিয়েবল রাখব। 
 * '#' পেলে skip বাড়াব। সাধারণ ক্যারেক্টার পেলে এবং skip > 0 হলে, ক্যারেক্টারটি ইগনোর করে skip কমাব।
 * যখন দুটি ভ্যালিড ক্যারেক্টার পাব, তখন তাদের তুলনা করব।
 * নিচে আমরা Stack এর অ্যাপ্রোচটি লিখছি যেহেতু এটি স্ট্যাকের চ্যাপ্টার, তবে Two pointer অ্যাপ্রোচটিও ইন্টারভিউয়ের জন্য গুরুত্বপূর্ণ।
 * 
 * Time Complexity: O(n + m) - দুটি স্ট্রিং একবার করে ট্রাভার্স করা হচ্ছে।
 * Space Complexity: O(n + m) - স্ট্রিং তৈরির জন্য বা স্ট্যাকের জন্য।
 */