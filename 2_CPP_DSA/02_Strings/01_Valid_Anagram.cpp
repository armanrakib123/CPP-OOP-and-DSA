#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isAnagram(string s, string t) {
        if (s.length() != t.length()) return false;
        
        vector<int> count(26, 0);
        
        for (int i = 0; i < s.length(); i++) {
            count[s[i] - 'a']++;
            count[t[i] - 'a']--;
        }
        
        for (int c : count) {
            if (c != 0) return false;
        }
        
        return true;
    }
};

int main() {
    Solution sol;
    cout << "isAnagram(\"anagram\", \"nagaram\"): " << (sol.isAnagram("anagram", "nagaram") ? "True" : "False") << endl;
    return 0;
}

























/*
 * Problem: 242. Valid Anagram (LeetCode Easy)
 * 
 * Approach & Intuition:
 * দুটি স্ট্রিং দেওয়া আছে। আমাদের চেক করতে হবে তারা একে অপরের Anagram কি না।
 * Anagram মানে হলো একটি স্ট্রিংয়ের অক্ষরগুলোকে এদিক-ওদিক করে অন্য স্ট্রিংটি বানানো যায় কি না।
 * 
 * Optimal Approach (Frequency Counter):
 * আমরা একটি 26 সাইজের integer array নেব (যেহেতু শুধু ছোট হাতের ইংরেজি অক্ষর)।
 * প্রথম স্ট্রিংয়ের প্রতিটি অক্ষরের জন্য অ্যারেতে count বাড়াব।
 * দ্বিতীয় স্ট্রিংয়ের প্রতিটি অক্ষরের জন্য অ্যারেতে count কমাব।
 * সবশেষে যদি অ্যারের সব উপাদান 0 হয়, তার মানে দুটি স্ট্রিংয়ে সমান সংখ্যক অক্ষর আছে এবং তারা Anagram।
 * 
 * Time Complexity: O(n) - যেখানে n হলো স্ট্রিংয়ের দৈর্ঘ্য।
 * Space Complexity: O(1) - 26 সাইজের ফিক্সড অ্যারে ব্যবহার করছি।
 */