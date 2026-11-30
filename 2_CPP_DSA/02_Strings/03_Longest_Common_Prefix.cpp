#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        if (strs.empty()) return "";
        
        // প্রথম স্ট্রিংয়ের প্রতিটি ক্যারেক্টার লুপ করছি
        for (int i = 0; i < strs[0].length(); i++) {
            char c = strs[0][i];
            
            // বাকি স্ট্রিংগুলোর i-তম ক্যারেক্টার চেক করছি
            for (int j = 1; j < strs.size(); j++) {
                // যদি অন্য কোনো স্ট্রিং ছোট হয় বা ক্যারেক্টার না মিলে
                if (i == strs[j].length() || strs[j][i] != c) {
                    return strs[0].substr(0, i); // i-তম ক্যারেক্টারের আগ পর্যন্ত রিটার্ন করব
                }
            }
        }
        
        return strs[0]; // যদি প্রথম স্ট্রিং পুরোটাই কমন হয়
    }
};

int main() {
    Solution sol;
    vector<string> strs = {"flower", "flow", "flight"};
    cout << "Longest Common Prefix: " << sol.longestCommonPrefix(strs) << endl; // Output: "fl"
    return 0;
}


























/*
 * Problem: 14. Longest Common Prefix (LeetCode Easy)
 * 
 * Approach & Intuition:
 * কয়েকটি স্ট্রিংয়ের মধ্যে সবচেয়ে বড় কমন প্রিফিক্স (শুরুর দিকের কমন অংশ) বের করতে হবে।
 * 
 * Optimal Approach (Vertical Scanning):
 * আমরা প্রথম স্ট্রিংয়ের প্রতিটি ক্যারেক্টার ধরে ধরে অন্য সব স্ট্রিংয়ের একই ইনডেক্সের ক্যারেক্টারের সাথে মেলাব।
 * যদি কোনো স্ট্রিং শেষ হয়ে যায় অথবা ক্যারেক্টার না মিলে, তবে ওই মুহূর্ত পর্যন্ত যতটুকু মিলেছে সেটাই আমাদের উত্তর।
 * 
 * Time Complexity: O(S) - যেখানে S হলো সবগুলো স্ট্রিংয়ের মোট ক্যারেক্টার সংখ্যা।
 * Space Complexity: O(1) - ইন-প্লেস চেকিং।
 */