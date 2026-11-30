#include <iostream>
#include <string>

using namespace std;

class Solution {
public:
    int countSubstrings(string s) {
        int count = 0;
        for (int i = 0; i < s.length(); i++) {
            count += expandAndCount(s, i, i);     // বিজোড় দৈর্ঘ্যের প্যালিনড্রোম
            count += expandAndCount(s, i, i + 1); // জোড় দৈর্ঘ্যের প্যালিনড্রোম
        }
        return count;
    }
    
private:
    int expandAndCount(const string& s, int left, int right) {
        int count = 0;
        while (left >= 0 && right < s.length() && s[left] == s[right]) {
            count++; // একটি প্যালিনড্রোম পাওয়া গেল
            left--;
            right++;
        }
        return count;
    }
};

int main() {
    Solution sol;
    cout << "Palindromic Substrings ('abc'): " << sol.countSubstrings("abc") << endl; // Output: 3 (a, b, c)
    cout << "Palindromic Substrings ('aaa'): " << sol.countSubstrings("aaa") << endl; // Output: 6 (a, a, a, aa, aa, aaa)
    return 0;
}


































/*
 * Problem: 647. Palindromic Substrings (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিংয়ে মোট কতগুলো প্যালিনড্রোম সাব-স্ট্রিং আছে তা বের করতে হবে।
 * 
 * Optimal Approach (Expand Around Center):
 * আগের সমস্যার (Longest Palindromic Substring) মতোই, আমরা প্রতিটি ক্যারেক্টার (এবং জোড়া ক্যারেক্টার) কে কেন্দ্র ধরে দুই দিকে ছড়াব।
 * যতবার দুই দিকের ক্যারেক্টার মিলবে, ততবার একটি নতুন প্যালিনড্রোম সাব-স্ট্রিং পাওয়া গেল বলে কাউন্ট বাড়াব।
 * 
 * Time Complexity: O(n^2) - যেখানে n হলো স্ট্রিংয়ের দৈর্ঘ্য।
 * Space Complexity: O(1) - কোনো অতিরিক্ত স্পেস নেই।
 */