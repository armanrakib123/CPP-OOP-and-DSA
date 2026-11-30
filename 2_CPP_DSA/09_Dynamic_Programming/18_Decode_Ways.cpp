#include <iostream>
#include <string>
#include <vector>

using namespace std;


class Solution {
public:
    int numDecodings(string s) {
        if (s.empty() || s[0] == '0') return 0;
        
        int n = s.length();
        int prev2 = 1; // Empty string base case (dp[i-2])
        int prev1 = 1; // 1 char base case (dp[i-1])
        
        for (int i = 1; i < n; i++) {
            int currentWays = 0;
            
            // ১ ডিজিটের চেক (1 to 9)
            if (s[i] != '0') {
                currentWays += prev1;
            }
            
            // ২ ডিজিটের চেক (10 to 26)
            int twoDigit = stoi(s.substr(i - 1, 2)); // i-1 এবং i মিলে ২ ডিজিট
            if (twoDigit >= 10 && twoDigit <= 26) {
                currentWays += prev2;
            }
            
            prev2 = prev1;
            prev1 = currentWays;
        }
        
        return prev1;
    }
};

int main() {
    string s = "226";
    
    Solution sol;
    cout << "Decode Ways: " << sol.numDecodings(s) << endl; 
    // Output: 3 
    // Ways: "BZ" (2 26), "VF" (22 6), "BBF" (2 2 6)
    
    return 0;
}























/*
 * Problem: 91. Decode Ways (LeetCode Medium) - **FAANG Fibonacci Variation**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * 'A' -> "1", 'B' -> "2", ..., 'Z' -> "26" এভাবে ডিকোড করা যায়।
 * একটি ডিজিট স্ট্রিং দেওয়া আছে, একে কতগুলো ভিন্ন উপায়ে ডিকোড করা সম্ভব?
 * 
 * সমস্যাটি হলো "0" এর কোনো ভ্যালিড ক্যারেক্টার নেই। "0" শুধুমাত্র "10" (J) বা "20" (T) এর অংশ হিসেবে বসতে পারে।
 * এটি মূলত House Robber বা Climbing Stairs এর মতো একটি সমস্যা।
 * 
 * Optimal Approach (Space Optimized 1D DP):
 * `dp[i]` = স্ট্রিংয়ের প্রথম `i` টি ডিজিট ডিকোড করার উপায়।
 * ১. আমরা ১টি ডিজিট ডিকোড করতে পারি যদি সেটি "1" থেকে "9" এর মধ্যে হয় (অর্থাৎ '0' না হয়)। 
 *    তাহলে `dp[i] += dp[i-1]`।
 * ২. আমরা ২টি ডিজিট এক সাথে ডিকোড করতে পারি যদি তারা "10" থেকে "26" এর মধ্যে হয়।
 *    তাহলে `dp[i] += dp[i-2]`।
 * 
 * Space Optimization: 
 * যেহেতু শুধু (i-1) এবং (i-2) দরকার, আমরা `prev1` এবং `prev2` ব্যবহার করে স্পেস O(1) করতে পারি।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */