#include <iostream>
#include <string>
#include <vector>

using namespace std;


class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        if (ransomNote.length() > magazine.length()) {
            return false;
        }
        
        vector<int> count(26, 0);
        
        // magazine এর অক্ষরগুলো স্টোর করা
        for (char c : magazine) {
            count[c - 'a']++;
        }
        
        // ransomNote এর জন্য অক্ষরগুলো ব্যবহার করা
        for (char c : ransomNote) {
            count[c - 'a']--;
            
            // যদি পর্যাপ্ত অক্ষর না থাকে
            if (count[c - 'a'] < 0) {
                return false;
            }
        }
        
        return true;
    }
};

int main() {
    string ransomNote = "aa";
    string magazine = "aab";
    
    Solution sol;
    cout << "Can construct? " << (sol.canConstruct(ransomNote, magazine) ? "Yes" : "No") << endl; 
    // Output: Yes
    
    return 0;
}























/*
 * Problem: 383. Ransom Note (LeetCode Easy) - **FAANG Frequency Array**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `ransomNote` এবং `magazine` দেওয়া আছে। 
 * আপনাকে বলতে হবে `magazine` এর অক্ষরগুলো ব্যবহার করে কি `ransomNote` তৈরি করা সম্ভব?
 * শর্ত: `magazine` এর প্রতিটি অক্ষর সর্বোচ্চ একবারই ব্যবহার করা যাবে।
 * 
 * Optimal Approach (Frequency Array):
 * এটি হুবহু `Valid Anagram` প্রবলেমের মতো।
 * ১. যেহেতু শুধু ছোট হাতের ইংরেজি অক্ষর (a-z), তাই 26 সাইজের একটি ফ্রিকোয়েন্সি অ্যারে `count` নেব।
 * ২. প্রথমে `magazine` এর উপর লুপ চালিয়ে প্রতিটি অক্ষরের ফ্রিকোয়েন্সি (count) বাড়াব।
 * ৩. এরপর `ransomNote` এর উপর লুপ চালিয়ে প্রতিটি অক্ষরের ফ্রিকোয়েন্সি কমাব।
 * ৪. কমানোর সময় যদি দেখি কোনো অক্ষরের কাউন্ট 0 এর চেয়ে কম (negative) হয়ে গেছে, 
 *    তার মানে `magazine` এ ওই অক্ষরটি পর্যাপ্ত নেই! সাথে সাথে `false` রিটার্ন করব।
 * ৫. পুরো লুপ শেষে সব ঠিক থাকলে `true`।
 * 
 * Time Complexity: O(M + N) - যেখানে M এবং N হলো যথাক্রমে magazine এবং ransomNote এর দৈর্ঘ্য।
 * Space Complexity: O(1) - 26 সাইজের ফিক্সড অ্যারে।
 */