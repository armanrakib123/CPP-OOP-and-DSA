#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;


class Solution {
public:
    bool isAnagram(string s, string t) {
        if (s.length() != t.length()) {
            return false;
        }
        
        // 26 সাইজের ফ্রিকোয়েন্সি অ্যারে (সব 0 দিয়ে ইনিশিয়ালাইজ করা)
        vector<int> count(26, 0);
        
        // s এর জন্য বাড়ানো, t এর জন্য কমানো
        for (int i = 0; i < s.length(); i++) {
            count[s[i] - 'a']++;
            count[t[i] - 'a']--;
        }
        
        // যদি সবগুলো 0 হয়, তবে অ্যানাগ্রাম
        for (int i = 0; i < 26; i++) {
            if (count[i] != 0) {
                return false;
            }
        }
        
        return true;
    }
};

int main() {
    string s = "anagram";
    string t = "nagaram";
    
    Solution sol;
    cout << "Is Valid Anagram? " << (sol.isAnagram(s, t) ? "Yes" : "No") << endl; 
    // Output: Yes
    
    return 0;
}





























/*
 * Problem: 242. Valid Anagram (LeetCode Easy) - **FAANG Hash / Counting**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `s` এবং `t` দেওয়া আছে। 
 * যদি `t`, `s` এর একটি অ্যানাগ্রাম (Anagram) হয়, তবে `true` রিটার্ন করো। 
 * (অ্যানাগ্রাম মানে হলো দুটি স্ট্রিংয়ে একই অক্ষরগুলো ঠিক একই সংখ্যক বার আছে, শুধু অর্ডার ভিন্ন)।
 * 
 * Optimal Approach (Frequency Array / Hash Map):
 * ১. প্রথমে চেক করব দুটি স্ট্রিংয়ের দৈর্ঘ্য সমান কিনা। সমান না হলে অ্যানাগ্রাম হতে পারে না (Return false)।
 * ২. যেহেতু এখানে শুধু ছোট হাতের ইংরেজি অক্ষর (lowercase english letters) থাকে, 
 *    তাই আমরা Hash Map এর বদলে একটি 26 সাইজের অ্যারে `count` ব্যবহার করতে পারি (যা আরও ফাস্ট)।
 * ৩. `s` এর উপর লুপ চালিয়ে অক্ষরগুলোর ফ্রিকোয়েন্সি বাড়াব: `count[c - 'a']++`।
 * ৪. `t` এর উপর লুপ চালিয়ে অক্ষরগুলোর ফ্রিকোয়েন্সি কমাব: `count[c - 'a']--`।
 * ۵. সবশেষে `count` অ্যারে চেক করব। যদি সবগুলো মান 0 হয়, তবে এটি অ্যানাগ্রাম!
 * 
 * Time Complexity: O(N) - যেখানে N হলো স্ট্রিংয়ের দৈর্ঘ্য।
 * Space Complexity: O(1) - কারণ অ্যারের সাইজ ফিক্সড (26)।
 */