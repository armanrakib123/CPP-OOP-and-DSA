#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isMatch(string s, string p) {
        int i = 0, j = 0;
        int match = -1, starIdx = -1;
        
        while (i < s.length()) {
            // ক্যারেক্টার মিললে বা '?' হলে
            if (j < p.length() && (p[j] == '?' || s[i] == p[j])) {
                i++;
                j++;
            }
            // '*' পেলে তার অবস্থান মনে রাখি
            else if (j < p.length() && p[j] == '*') {
                starIdx = j;
                match = i;
                j++; // '*' কে আপাতত ফাঁকা (empty) হিসেবে ধরি
            }
            // না মিললে এবং আগে '*' থাকলে
            else if (starIdx != -1) {
                j = starIdx + 1; // প্যাটার্নকে আবার '*' এর পরে নিয়ে যাই
                match++;         // স্ট্রিংয়ে আরেকটু সামনে এগোই ('*' দিয়ে ম্যাচ করাই)
                i = match;
            }
            // না মিললে এবং কোনো '*' না থাকলে
            else {
                return false;
            }
        }
        
        // প্যাটার্নের শেষে অতিরিক্ত '*' থাকলে
        while (j < p.length() && p[j] == '*') {
            j++;
        }
        
        return j == p.length();
    }
};

int main() {
    Solution sol;
    cout << "Wildcard Match ('adceb', '*a*b'): " << (sol.isMatch("adceb", "*a*b") ? "True" : "False") << endl; // Output: True
    return 0;
}



























/*
 * Problem: 44. Wildcard Matching (LeetCode Hard)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিং s এবং একটি প্যাটার্ন p দেওয়া আছে। 
 * '?' যেকোনো একটি ক্যারেক্টারকে নির্দেশ করে।
 * '*' শূন্য বা একাধিক ক্যারেক্টারকে নির্দেশ করে।
 * 
 * Optimal Approach (Two Pointers / Greedy):
 * আমরা s এবং p এর উপর দুটি পয়েন্টার চালাব (i এবং j)।
 * যদি s[i] == p[j] বা p[j] == '?' হয়, তবে দুটোই এক ঘর এগোবে।
 * যদি p[j] == '*' হয়, আমরা '*' এর পজিশন (starIdx) এবং s এর বর্তমান পজিশন (match) মনে রাখব। এবং j কে এগোব।
 * যদি ক্যারেক্টার না মিলে, কিন্তু আগে কোনো '*' দেখা গিয়ে থাকে, তবে আমরা j কে '*' এর ঠিক পরের ঘরে নেব 
 * এবং i কে match + 1 এ নিয়ে যাব (অর্থাৎ আমরা ধরে নেব '*' বর্তমান s[i] কে নিয়ে নিয়েছে)।
 * যদি কিছুই না মিলে এবং আগে কোনো '*' ও না থাকে, তবে false.
 * 
 * Time Complexity: O(S * P) worst case, তবে গড়ে O(S + P)
 * Space Complexity: O(1)
 */