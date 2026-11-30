#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> result;
        int s_len = s.length();
        int p_len = p.length();
        
        if (s_len < p_len) return result;
        
        vector<int> p_count(26, 0);
        vector<int> s_count(26, 0);
        
        // প্রথম উইন্ডো সেটআপ
        for (int i = 0; i < p_len; i++) {
            p_count[p[i] - 'a']++;
            s_count[s[i] - 'a']++;
        }
        
        // প্রথম উইন্ডো চেক
        if (p_count == s_count) {
            result.push_back(0);
        }
        
        // উইন্ডো স্লাইডিং
        for (int i = p_len; i < s_len; i++) {
            // নতুন অক্ষর ঢোকানো
            s_count[s[i] - 'a']++;
            
            // পুরনো অক্ষর বের করা
            s_count[s[i - p_len] - 'a']--;
            
            // উইন্ডো ম্যাচিং চেক
            if (p_count == s_count) {
                // অ্যানাগ্রামের শুরুর ইনডেক্স হলো: বর্তমান ইনডেক্স - উইন্ডো সাইজ + 1
                result.push_back(i - p_len + 1);
            }
        }
        
        return result;
    }
};

int main() {
    string s = "cbaebabacd";
    string p = "abc";
    
    Solution sol;
    vector<int> res = sol.findAnagrams(s, p);
    
    cout << "Anagram starting indices: ";
    for (int index : res) cout << index << " ";
    cout << endl;
    // Output: 0 6 ("cba" and "bac")
    
    return 0;
}




























/*
 * Problem: 438. Find All Anagrams in a String (LeetCode Medium) - **FAANG Sliding Window + Hashing**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `s` এবং `p` দেওয়া আছে। 
 * `s` এর ভেতরে `p` এর যতগুলো অ্যানাগ্রাম সাবস্ট্রিং (substring) আছে, তাদের শুরুর ইনডেক্সগুলো রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Sliding Window with Frequency Map):
 * ১. `p` এর সাইজের একটি "স্লাইডিং উইন্ডো" নেব। 
 * ২. `p_count` এবং `s_count` নামের দুটি 26 সাইজের ফ্রিকোয়েন্সি অ্যারে রাখব।
 * ৩. প্রথমে উইন্ডোর সাইজ পর্যন্ত (`p.length()`) `s` এবং `p` এর ফ্রিকোয়েন্সি গুনব।
 * ৪. চেক করব `p_count == s_count` কিনা। যদি হয়, তবে ইনডেক্স 0 একটি অ্যানাগ্রামের শুরু।
 * ৫. এরপর উইন্ডোটিকে এক ঘর করে ডানদিকে সরাব (Sliding):
 *    - নতুন যে অক্ষরটি উইন্ডোতে ঢুকবে, তার ফ্রিকোয়েন্সি বাড়াব: `s_count[s[i] - 'a']++`।
 *    - যে অক্ষরটি উইন্ডো থেকে বের হয়ে যাবে (বামদিকের), তার ফ্রিকোয়েন্সি কমাব: `s_count[s[i - p.length()] - 'a']--`।
 *    - আবার চেক করব `p_count == s_count` কিনা।
 * 
 * Time Complexity: O(N) - যেখানে N হলো s এর দৈর্ঘ্য। (26 সাইজের অ্যারে তুলনা করা O(1) এর সমতুল্য)।
 * Space Complexity: O(1) - 26 সাইজের দুটি অ্যারের জন্য।
 */