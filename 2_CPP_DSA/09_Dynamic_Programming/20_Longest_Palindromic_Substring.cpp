#include <iostream>
#include <string>

using namespace std;


class Solution {
private:
    int expandAndGetLength(string& s, int left, int right) {
        while (left >= 0 && right < s.length() && s[left] == s[right]) {
            left--;
            right++;
        }
        // এক্সপ্যান্ড শেষে left এবং right একটি ইনভ্যালিড স্টেটে থাকে। তাই length = (right - 1) - (left + 1) + 1 = right - left - 1
        return right - left - 1; 
    }

public:
    string longestPalindrome(string s) {
        if (s.length() <= 1) return s;
        
        int start = 0; // লংগেস্ট প্যালিনড্রোমের শুরুর ইনডেক্স
        int maxLen = 0; // লংগেস্ট প্যালিনড্রোমের লেন্থ
        
        for (int i = 0; i < s.length(); i++) {
            // Odd length
            int len1 = expandAndGetLength(s, i, i);
            // Even length
            int len2 = expandAndGetLength(s, i, i + 1);
            
            int len = max(len1, len2);
            
            // যদি নতুন বড় প্যালিনড্রোম পাই
            if (len > maxLen) {
                maxLen = len;
                // সেন্টার ইনডেক্স থেকে শুরু বের করার সূত্র
                start = i - (len - 1) / 2;
            }
        }
        
        return s.substr(start, maxLen);
    }
};

int main() {
    string s = "babad";
    
    Solution sol;
    cout << "Longest Palindromic Substring: " << sol.longestPalindrome(s) << endl; 
    // Output: "bab" (বা "aba")
    
    return 0;
}























/*
 * Problem: 5. Longest Palindromic Substring (LeetCode Medium) - **FAANG Most Frequent**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে। এর মধ্যে সবচেয়ে বড় (Longest) প্যালিনড্রোমিক সাবস্ট্রিংটি রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Expand Around Center):
 * এটি হুবহু `Palindromic Substrings` এর মতই। তবে এখানে আমরা কতগুলো প্যালিনড্রোম আছে তা কাউন্ট করব না, 
 * বরং এক্সপ্যান্ড করার পর যেটির লেন্থ (length) সবচেয়ে বেশি হবে, আমরা সেই স্ট্রিংয়ের শুরু ইনডেক্স এবং লেন্থ সেভ করে রাখব।
 * সবশেষে সেই লেন্থের সাবস্ট্রিংটি রিটার্ন করব।
 * 
 * Time Complexity: O(N^2)
 * Space Complexity: O(1) - শুধু ভ্যারিয়েবল ব্যবহার করা হয়েছে (সাবস্ট্রিং রিটার্ন বাদে)।
 */