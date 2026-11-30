#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> map;
        
        for (string s : strs) {
            string key = s;
            sort(key.begin(), key.end()); // সর্ট করে key বানালাম
            map[key].push_back(s); // মূল স্ট্রিংটি ম্যাপে পুশ করলাম
        }
        
        vector<vector<string>> result;
        for (auto& pair : map) {
            result.push_back(pair.second);
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<string> strs = {"eat","tea","tan","ate","nat","bat"};
    vector<vector<string>> result = sol.groupAnagrams(strs);
    
    for (auto& group : result) {
        cout << "[ ";
        for (string s : group) cout << s << " ";
        cout << "]\n";
    }
    // Output:
    // [ bat ]
    // [ tan nat ]
    // [ eat tea ate ]
    
    return 0;
}


































/*
 * Problem: 49. Group Anagrams (LeetCode Medium)
 * 
 * Approach & Intuition:
 * অনেকগুলো স্ট্রিং দেওয়া আছে। আমাদের কাজ হলো যারা একে অপরের Anagram, তাদেরকে এক গ্রুপে রাখা।
 * 
 * Optimal Approach (Sorting as Key in Hash Map):
 * দুটি স্ট্রিং যদি Anagram হয়, তবে তাদের সর্ট (sort) করলে একই স্ট্রিং পাওয়া যাবে।
 * (যেমন "eat" এবং "tea" সর্ট করলে দুটোই "aet" হবে)।
 * আমরা একটি Hash Map (unordered_map<string, vector<string>>) নেব। 
 * প্রতিটি স্ট্রিংকে সর্ট করে সেটিকে key হিসেবে ব্যবহার করব এবং মূল স্ট্রিংটিকে ওই key এর value (vector) তে যোগ করব।
 * 
 * Time Complexity: O(N * K log K) - N হলো স্ট্রিংয়ের সংখ্যা এবং K হলো সর্বোচ্চ স্ট্রিংয়ের দৈর্ঘ্য (সর্ট করার জন্য K log K)।
 * Space Complexity: O(N * K) - Hash map এ ডেটা রাখার জন্য।
 */