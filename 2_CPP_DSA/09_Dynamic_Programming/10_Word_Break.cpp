#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;


class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        int n = s.length();
        
        vector<bool> dp(n + 1, false);
        dp[0] = true; // Base case: Empty string
        
        for (int i = 1; i <= n; i++) {
            // j হলো ব্রেকিং পয়েন্ট
            for (int j = 0; j < i; j++) {
                // যদি প্রথম j অক্ষর ভ্যালিড হয় এবং বাকি অংশ (j থেকে i পর্যন্ত) ডিকশনারিতে থাকে
                if (dp[j] && dict.find(s.substr(j, i - j)) != dict.end()) {
                    dp[i] = true;
                    break; // i-তম লেন্থ পর্যন্ত বানানো গেছে, তাই j এর লুপ আর চালানোর দরকার নেই
                }
            }
        }
        
        return dp[n];
    }
};

int main() {
    string s = "leetcode";
    vector<string> wordDict = {"leet", "code"};
    
    Solution sol;
    cout << "Can Word Break? " << (sol.wordBreak(s, wordDict) ? "Yes" : "No") << endl; 
    // Output: Yes
    
    string s2 = "catsandog";
    vector<string> wordDict2 = {"cats", "dog", "sand", "and", "cat"};
    cout << "Can Word Break 2? " << (sol.wordBreak(s2, wordDict2) ? "Yes" : "No") << endl; 
    // Output: No
    
    return 0;
}




























/*
 * Problem: 139. Word Break (LeetCode Medium) - **FAANG Essential String DP**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং `s` এবং কিছু শব্দের ডিকশনারি `wordDict` দেওয়া আছে।
 * আমাদের বলতে হবে, `s` স্ট্রিংটিকে ডিকশনারির এক বা একাধিক শব্দের মাধ্যমে ভেঙে তৈরি করা যায় কিনা। 
 * ডিকশনারির শব্দগুলো বারবার ব্যবহার করা যেতে পারে।
 * 
 * Optimal Approach (1D DP - Tabulation):
 * `dp[i]` = স্ট্রিংয়ের প্রথম `i` টি অক্ষর ডিকশনারির শব্দগুলো দিয়ে বানানো সম্ভব কিনা (true/false)।
 * ১. `dp[0] = true`, কারণ খালি স্ট্রিং (0 length) সবসময়ই ভ্যালিড।
 * ২. `dp` অ্যারের সাইজ হবে `s.length() + 1`।
 * ৩. একটি ডাবল লুপ চালাব। `i` হবে স্ট্রিংয়ের বর্তমান দৈর্ঘ্য, এবং `j` হবে ভাঙার পয়েন্ট (0 থেকে i-1 পর্যন্ত)।
 * ৪. যদি `dp[j] == true` হয় (অর্থাৎ প্রথম `j` অক্ষর দিয়ে শব্দ বানানো যায়), 
 *    তাহলে আমরা চেক করব বাকি সাবস্ট্রিং `s.substr(j, i - j)` ডিকশনারিতে আছে কিনা।
 * ৫. যদি থাকে, তবে `dp[i] = true` করে দেব এবং লুপ ব্রেক করব (কারণ একবার true পেলেই হলো)।
 * 
 * Time Complexity: O(N^3) - N হলো স্ট্রিংয়ের দৈর্ঘ্য। ২টি লুপ O(N^2) এবং `substr` তৈরি করতে O(N)।
 * Space Complexity: O(N) - 1D DP Array এবং Set।
 */