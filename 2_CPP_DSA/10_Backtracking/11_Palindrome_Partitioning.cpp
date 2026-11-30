#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
private:
    bool isPalindrome(const string& s, int left, int right) {
        while (left < right) {
            if (s[left] != s[right]) return false;
            left++;
            right--;
        }
        return true;
    }

    void backtrack(int start, const string& s, vector<string>& current, vector<vector<string>>& result) {
        if (start == s.length()) {
            result.push_back(current);
            return;
        }
        
        for (int end = start; end < s.length(); end++) {
            // যদি বর্তমান সাবস্ট্রিংটি প্যালিনড্রোম হয়
            if (isPalindrome(s, start, end)) {
                current.push_back(s.substr(start, end - start + 1));
                
                // পরবর্তী পার্টিশনের জন্য কল
                backtrack(end + 1, s, current, result);
                
                // Backtrack
                current.pop_back();
            }
        }
    }

public:
    vector<vector<string>> partition(string s) {
        vector<vector<string>> result;
        vector<string> current;
        backtrack(0, s, current, result);
        return result;
    }
};

int main() {
    string s = "aab";
    
    Solution sol;
    vector<vector<string>> res = sol.partition(s);
    
    cout << "Palindrome Partitions:\n";
    for (auto& partition : res) {
        cout << "[ ";
        for (string p : partition) cout << p << " ";
        cout << "]\n";
    }
    // Output: [ a a b ], [ aa b ]
    
    return 0;
}






















/*
 * Problem: 131. Palindrome Partitioning (LeetCode Medium) - **FAANG String Backtracking**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং `s` দেওয়া আছে। একে এমনভাবে ভাগ (partition) করতে হবে যেন প্রতিটি ভাগ একটি প্যালিনড্রোম হয়।
 * সব ধরনের প্যালিনড্রোম পার্টিশন বের করতে হবে।
 * 
 * Optimal Approach (Backtracking + Palindrome Check):
 * ১. একটি রিকার্সিভ ফাংশন `backtrack(start)` নেব। `start` হলো যেখান থেকে পার্টিশন শুরু হবে।
 * ২. যদি `start == s.length()` হয়, মানে আমরা পুরো স্ট্রিংটিকে সফলভাবে ভাগ করেছি। তখন `current` পার্টিশন লিস্টকে রেজাল্টে পুশ করব।
 * ৩. `end` ইনডেক্সটি `start` থেকে শুরু করে স্ট্রিংয়ের শেষ পর্যন্ত লুপ করবে।
 * ৪. আমরা চেক করব `s.substr(start, end - start + 1)` অংশটি প্যালিনড্রোম কিনা।
 * ৫. যদি প্যালিনড্রোম হয়, তবে তাকে `current` এ পুশ করে `backtrack(end + 1)` কল করব।
 * ৬. ফিরে আসার পর পপ করে দেব (Backtracking)।
 * 
 * Time Complexity: O(N * 2^N) - সবচেয়ে খারাপ ক্ষেত্রে (যেমন "aaaaa"), 2^N টি পার্টিশন হতে পারে এবং প্যালিনড্রোম চেক করতে O(N) লাগে।
 * Space Complexity: O(N) - রিকার্সন স্ট্যাক।
 */