#include <iostream>
#include <string>

using namespace std;


class Solution {
private:
    int expandAndCount(string& s, int left, int right) {
        int count = 0;
        // যতক্ষণ প্যালিনড্রোম থাকে
        while (left >= 0 && right < s.length() && s[left] == s[right]) {
            count++;
            left--;
            right++;
        }
        return count;
    }

public:
    int countSubstrings(string s) {
        int totalPalindromes = 0;
        
        for (int i = 0; i < s.length(); i++) {
            // Odd length palindromes (সেন্টার একটি অক্ষর)
            totalPalindromes += expandAndCount(s, i, i);
            
            // Even length palindromes (সেন্টার দুটি অক্ষরের মাঝে)
            totalPalindromes += expandAndCount(s, i, i + 1);
        }
        
        return totalPalindromes;
    }
};

int main() {
    string s = "abc";
    
    Solution sol;
    cout << "Palindromic Substrings (abc): " << sol.countSubstrings(s) << endl; 
    // Output: 3 ("a", "b", "c")
    
    string s2 = "aaa";
    cout << "Palindromic Substrings (aaa): " << sol.countSubstrings(s2) << endl; 
    // Output: 6 ("a", "a", "a", "aa", "aa", "aaa")
    
    return 0;
}





















/*
 * Problem: 647. Palindromic Substrings (LeetCode Medium) - **FAANG Expand Around Center**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে। এর মধ্যে কতগুলো প্যালিনড্রোমিক সাবস্ট্রিং (Palindromic Substrings) আছে তা বের করতে হবে।
 * 
 * Optimal Approach (Expand Around Center):
 * DP দিয়ে (O(N^2) time & space) করা যায়, কিন্তু "Expand Around Center" মেথডে Space Complexity O(1) হয়।
 * প্যালিনড্রোম মাঝখান থেকে দুই দিকে সমান হয়। 
 * ১. একটি স্ট্রিংয়ে `2N - 1` টি সম্ভাব্য সেন্টার থাকতে পারে (অক্ষরগুলো নিজে একটি সেন্টার, এবং দুটি অক্ষরের মাঝখানের ফাঁকা জায়গাও একটি সেন্টার হতে পারে)।
 * ২. প্রতিটি সেন্টারের জন্য আমরা দুই দিকে (left, right) এক্সপ্যান্ড করব।
 * ৩. যতক্ষণ `s[left] == s[right]` হবে, আমরা একটি করে নতুন প্যালিনড্রোম পাব এবং কাউন্ট বাড়াব।
 * 
 * Time Complexity: O(N^2)
 * Space Complexity: O(1)
 */