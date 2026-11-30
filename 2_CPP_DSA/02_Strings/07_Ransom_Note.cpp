#include <iostream>
#include <string>
#include <vector>

using namespace std;


class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        vector<int> count(26, 0);
        
        // magazine এর ক্যারেক্টারগুলো কাউন্ট করছি
        for (char c : magazine) {
            count[c - 'a']++;
        }
        
        // ransomNote এর জন্য ক্যারেক্টার কমাচ্ছি
        for (char c : ransomNote) {
            if (--count[c - 'a'] < 0) {
                return false; // ক্যারেক্টার শেষ হয়ে গেছে
            }
        }
        
        return true;
    }
};

int main() {
    Solution sol;
    cout << "Ransom Note ('aa', 'aab'): " << (sol.canConstruct("aa", "aab") ? "True" : "False") << endl; // Output: True
    return 0;
}

































/*
 * Problem: 383. Ransom Note (LeetCode Easy)
 * 
 * Approach & Intuition:
 * দুটি স্ট্রিং দেওয়া আছে: ransomNote এবং magazine।
 * আমাদের দেখতে হবে magazine এর ক্যারেক্টারগুলো ব্যবহার করে ransomNote বানানো সম্ভব কি না।
 * magazine এর প্রতিটি ক্যারেক্টার মাত্র একবার ব্যবহার করা যাবে।
 * 
 * Optimal Approach (Frequency Array):
 * আমরা ২৬ সাইজের একটি অ্যারে ব্যবহার করে magazine এ কোন ক্যারেক্টার কতবার আছে তা সংরক্ষণ করব।
 * এরপর ransomNote এর প্রতিটি ক্যারেক্টারের জন্য সেই অ্যারে থেকে একটি করে ক্যারেক্টার কমাব।
 * যদি কোনো ক্যারেক্টারের পরিমাণ 0 এর নিচে নেমে যায়, তার মানে magazine এ পর্যাপ্ত ক্যারেক্টার নেই, তাই false রিটার্ন করব।
 * 
 * Time Complexity: O(m + n) - দুটি স্ট্রিং একবার করে ট্রাভার্স করছি।
 * Space Complexity: O(1) - ফিক্সড সাইজের অ্যারে।
 */