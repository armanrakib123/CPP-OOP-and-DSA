#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> result;
        if (s.length() < p.length()) return result;
        
        vector<int> pCount(26, 0);
        vector<int> sCount(26, 0);
        
        // p এর ফ্রিকোয়েন্সি তৈরি এবং s এর প্রথম উইন্ডো তৈরি
        for (int i = 0; i < p.length(); i++) {
            pCount[p[i] - 'a']++;
            sCount[s[i] - 'a']++;
        }
        
        if (pCount == sCount) result.push_back(0);
        
        // Sliding Window
        for (int i = p.length(); i < s.length(); i++) {
            // নতুন ক্যারেক্টার উইন্ডোতে যোগ করছি
            sCount[s[i] - 'a']++;
            // পুরনো ক্যারেক্টার উইন্ডো থেকে বাদ দিচ্ছি
            sCount[s[i - p.length()] - 'a']--;
            
            // চেক করছি
            if (pCount == sCount) {
                result.push_back(i - p.length() + 1);
            }
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<int> result = sol.findAnagrams("cbaebabacd", "abc");
    
    cout << "Anagram Indices: [ ";
    for (int idx : result) cout << idx << " ";
    cout << "]" << endl; // Output: [0, 6]
    
    return 0;
}





























/*
 * Problem: 438. Find All Anagrams in a String (LeetCode Medium)
 * 
 * Approach & Intuition:
 * দুটি স্ট্রিং s এবং p দেওয়া আছে। s এর মধ্যে p এর যতগুলো Anagram আছে, তাদের শুরুর ইনডেক্স রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Sliding Window + Frequency Array):
 * আমরা p এর সাইজের একটি উইন্ডো s এর উপর সরাব।
 * p এর ক্যারেক্টার ফ্রিকোয়েন্সি একটি ২৬ সাইজের অ্যারেতে রাখব।
 * s এর উইন্ডোর ক্যারেক্টারগুলোর ফ্রিকোয়েন্সি অন্য একটি ২৬ সাইজের অ্যারেতে রাখব।
 * উইন্ডো ডানদিকে সরানোর সময় নতুন ক্যারেক্টার যোগ করব এবং বাম দিকের ক্যারেক্টার বাদ দেব।
 * যদি দুটি অ্যারে সমান হয়, তার মানে Anagram পাওয়া গেছে।
 * 
 * Time Complexity: O(n) - যেখানে n হলো s এর দৈর্ঘ্য।
 * Space Complexity: O(1) - ২৬ সাইজের ফিক্সড অ্যারে।
 */