#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;


class Solution {
public:
    bool isIsomorphic(string s, string t) {
        if (s.length() != t.length()) return false;
        
        unordered_map<char, char> map_s_to_t;
        unordered_map<char, char> map_t_to_s;
        
        for (int i = 0; i < s.length(); i++) {
            char c1 = s[i];
            char c2 = t[i];
            
            // s -> t ম্যাপিং চেক
            if (map_s_to_t.find(c1) != map_s_to_t.end()) {
                if (map_s_to_t[c1] != c2) return false;
            } else {
                map_s_to_t[c1] = c2;
            }
            
            // t -> s ম্যাপিং চেক (একই c2 যেন অন্য কোনো c1 এ ম্যাপ না হয়)
            if (map_t_to_s.find(c2) != map_t_to_s.end()) {
                if (map_t_to_s[c2] != c1) return false;
            } else {
                map_t_to_s[c2] = c1;
            }
        }
        
        return true;
    }
};

int main() {
    string s = "egg";
    string t = "add";
    
    Solution sol;
    cout << "Are Isomorphic? " << (sol.isIsomorphic(s, t) ? "Yes" : "No") << endl; 
    // Output: Yes (e->a, g->d)
    
    string s2 = "foo";
    string t2 = "bar";
    cout << "Are Isomorphic (2)? " << (sol.isIsomorphic(s2, t2) ? "Yes" : "No") << endl; 
    // Output: No (o cannot map to both a and r)
    
    return 0;
}

























/*
 * Problem: 205. Isomorphic Strings (LeetCode Easy) - **FAANG Bi-directional Mapping**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `s` এবং `t` দেওয়া আছে। 
 * যদি `s` এর প্রতিটি ইউনিক অক্ষরকে `t` এর একটি ইউনিক অক্ষর দিয়ে রিপ্লেস করে `t` স্ট্রিংটি বানানো যায়, 
 * তবে তারা আইসোমরফিক (Isomorphic)।
 * শর্ত:
 * ১. কোনো দুটি অক্ষর একই অক্ষরে ম্যাপ হতে পারবে না (No two characters may map to the same character)।
 * ২. একটি অক্ষর নিজেকেই ম্যাপ করতে পারে।
 * ৩. ম্যাপের অর্ডার (সিরিয়াল) ঠিক থাকতে হবে।
 * 
 * Optimal Approach (Two Hash Maps):
 * আমরা দুটি ম্যাপ নেব: `map_s_to_t` (s থেকে t এর ম্যাপিং) এবং `map_t_to_s` (t থেকে s এর ম্যাপিং)। 
 * এই দ্বিমুখী (Bi-directional) ম্যাপিং নিশ্চিত করবে যে শর্ত ১ ভঙ্গ হচ্ছে না।
 * ১. লুপ চালিয়ে দুটি স্ট্রিংয়ের i-তম অক্ষর `c1` এবং `c2` নেব।
 * ২. যদি `c1` আগে থেকেই ম্যাপে থাকে, তবে দেখব সেটি কি `c2` কেই পয়েন্ট করছে? না করলে `false`।
 * ৩. যদি `c2` আগে থেকেই দ্বিতীয় ম্যাপে থাকে, তবে দেখব সেটি কি `c1` কেই পয়েন্ট করছে? না করলে `false`।
 * ৪. যদি কোনোটিতেই না থাকে, তবে নতুন ম্যাপিং তৈরি করব: `map_s_to_t[c1] = c2` এবং `map_t_to_s[c2] = c1`।
 * 
 * (বিঃদ্রঃ 256 সাইজের অ্যারে দিয়ে করলে এটি অনেক ফাস্ট হয়)।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1) (256 ASCII ক্যারেক্টারের জন্য ম্যাপের সাইজ ফিক্সড)।
 */