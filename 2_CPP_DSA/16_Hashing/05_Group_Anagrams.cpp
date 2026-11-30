#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> anagramMap;
        
        for (string s : strs) {
            string original = s;
            
            // সর্ট করে signature বানানো
            sort(s.begin(), s.end());
            
            // ম্যাপে গ্রুপ করা
            anagramMap[s].push_back(original);
        }
        
        // রেজাল্ট তৈরি
        vector<vector<string>> result;
        for (auto& entry : anagramMap) {
            result.push_back(entry.second);
        }
        
        return result;
    }
};

int main() {
    vector<string> strs = {"eat", "tea", "tan", "ate", "nat", "bat"};
    
    Solution sol;
    vector<vector<string>> res = sol.groupAnagrams(strs);
    
    cout << "Grouped Anagrams:\n";
    for (auto& group : res) {
        cout << "[ ";
        for (string s : group) cout << s << " ";
        cout << "]\n";
    }
    /* Output:
       [ bat ]
       [ tan nat ]
       [ eat tea ate ]
    */
    
    return 0;
}



























/*
 * Problem: 49. Group Anagrams (LeetCode Medium) - **FAANG Hash Map with String Key**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু স্ট্রিং এর একটি অ্যারে দেওয়া আছে। 
 * যেসব স্ট্রিং একে অপরের অ্যানাগ্রাম, তাদেরকে একটি গ্রুপে (list) রাখতে হবে।
 * 
 * Optimal Approach (Hash Map with Sorted String as Key):
 * অ্যানাগ্রামের একটি চমৎকার বৈশিষ্ট্য হলো: 
 * যদি দুটি স্ট্রিং অ্যানাগ্রাম হয়, তবে তাদেরকে সর্ট (sort) করলে তারা হুবহু একই স্ট্রিংয়ে পরিণত হবে!
 * (যেমন "eat", "tea", "ate" কে সর্ট করলে তিনটিরই রেজাল্ট হবে "aet")।
 * 
 * ১. একটি ম্যাপ নেব: `unordered_map<string, vector<string>> anagramMap`।
 *    - Key হবে সর্ট করা স্ট্রিং (signature)।
 *    - Value হবে অরিজিনাল স্ট্রিংগুলোর একটি লিস্ট।
 * ২. প্রতিটি স্ট্রিংয়ের জন্য:
 *    - অরিজিনাল স্ট্রিংটি সেভ করে রাখব।
 *    - স্ট্রিংটিকে সর্ট করব।
 *    - সর্ট করা স্ট্রিংটিকে Key ধরে ম্যাপে অরিজিনাল স্ট্রিংটি পুশ করব: `anagramMap[sorted_str].push_back(original)`।
 * ৩. শেষে ম্যাপের সবগুলো ভ্যালু (vector of strings) একটি লিস্টে নিয়ে রিটার্ন করব।
 * 
 * Time Complexity: O(N * K log K) - যেখানে N হলো স্ট্রিংয়ের সংখ্যা এবং K হলো সর্বোচ্চ স্ট্রিং দৈর্ঘ্য (সর্টিংয়ের জন্য)।
 * Space Complexity: O(N * K) - ম্যাপের জন্য।
 */