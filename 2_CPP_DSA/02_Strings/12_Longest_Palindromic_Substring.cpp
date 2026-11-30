#include <iostream>
#include <string>

using namespace std;

class Solution {
public:
    string longestPalindrome(string s) {
        if (s.empty()) return "";
        int start = 0, maxLen = 0;
        
        for (int i = 0; i < s.length(); i++) {
            // বিজোড় দৈর্ঘ্যের জন্য
            int len1 = expandAroundCenter(s, i, i);
            // জোড় দৈর্ঘ্যের জন্য
            int len2 = expandAroundCenter(s, i, i + 1);
            
            int len = max(len1, len2);
            if (len > maxLen) {
                maxLen = len;
                // স্টার্ট ইনডেক্স বের করার সূত্র
                start = i - (len - 1) / 2;
            }
        }
        
        return s.substr(start, maxLen);
    }
    
private:
    int expandAroundCenter(const string& s, int left, int right) {
        while (left >= 0 && right < s.length() && s[left] == s[right]) {
            left--;
            right++;
        }
        // ছড়ানো শেষ হলে দৈর্ঘ্য হবে right - left - 1
        return right - left - 1;
    }
};

int main() {
    Solution sol;
    cout << "Longest Palindromic Substring: " << sol.longestPalindrome("babad") << endl; // Output: "bab" বা "aba"
    return 0;
}






























/*
 * Problem: 5. Longest Palindromic Substring (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিংয়ের মধ্যে সবচেয়ে বড় প্যালিনড্রোম সাব-স্ট্রিং বের করতে হবে।
 * 
 * Optimal Approach (Expand Around Center):
 * একটি প্যালিনড্রোম তার মাঝখান থেকে দুই দিকে সমানভাবে ছড়ায়। 
 * আমরা স্ট্রিংয়ের প্রতিটি ক্যারেক্টারকে কেন্দ্র (center) ধরে তার দুই দিকে ছড়ানোর চেষ্টা করব।
 * প্যালিনড্রোম বিজোড় দৈর্ঘ্যের হতে পারে (কেন্দ্র ১টি ক্যারেক্টার) অথবা জোড় দৈর্ঘ্যের হতে পারে (কেন্দ্র পাশাপাশি ২টি ক্যারেক্টার)।
 * 
 * Time Complexity: O(n^2) - প্রতিটি ক্যারেক্টারের জন্য ছড়ানোর কাজ করছি।
 * Space Complexity: O(1) - ইন-প্লেস সমাধান।
 */