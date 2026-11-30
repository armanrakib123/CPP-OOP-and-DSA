#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;

class Solution {
private:
    int maxSplits = 0;

    void backtrack(int start, string& s, unordered_set<string>& seen) {
        // Base case
        if (start == s.length()) {
            maxSplits = max(maxSplits, (int)seen.size());
            return;
        }
        
        // Pruning: যদি বাকি সবগুলো অক্ষরকে আলাদা আলাদা ভাগ করলেও ম্যাক্সিমাম ছাড়াতে না পারে
        if (seen.size() + (s.length() - start) <= maxSplits) {
            return;
        }
        
        string current = "";
        for (int end = start; end < s.length(); end++) {
            current += s[end];
            
            // যদি ইউনিক হয়
            if (seen.find(current) == seen.end()) {
                seen.insert(current);
                
                backtrack(end + 1, s, seen);
                
                seen.erase(current); // Backtrack
            }
        }
    }

public:
    int maxUniqueSplit(string s) {
        maxSplits = 0;
        unordered_set<string> seen;
        backtrack(0, s, seen);
        return maxSplits;
    }
};

int main() {
    string s = "ababccc";
    
    Solution sol;
    cout << "Max Unique Substrings: " << sol.maxUniqueSplit(s) << endl; 
    // Output: 5 ("a", "b", "ab", "c", "cc")
    
    return 0;
}






















/*
 * Problem: 1593. Split a String Into the Max Number of Unique Substrings (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে। এটিকে এমনভাবে ভাগ (split) করতে হবে যেন প্রতিটি ভাগ (substring) ইউনিক হয় (আগে ব্যবহার করা হয়নি)।
 * সর্বোচ্চ কতগুলো ইউনিক ভাগে ভাগ করা সম্ভব?
 * 
 * Optimal Approach (Backtracking with HashSet):
 * ১. `backtrack(start)` ফাংশন ব্যবহার করব।
 * ২. `start` থেকে শুরু করে স্ট্রিংয়ের শেষ পর্যন্ত (loop with `end`) বিভিন্ন দৈর্ঘ্যের সাবস্ট্রিং তৈরি করব।
 * ৩. যদি সেই সাবস্ট্রিংটি আমাদের `unordered_set` (যা ইউনিকনেস ট্র্যাক করে) এ না থাকে, তবে সেটি সেটে ইনসার্ট করব।
 * ৪. এরপর `backtrack(end + 1)` কল করে বাকি স্ট্রিং থেকে সর্বোচ্চ কত ভাগ পাওয়া যায় তা দেখব।
 * ৫. `max_splits = max(max_splits, 1 + next_splits)` আপডেট করব।
 * ৬. রিকার্সন থেকে ফেরার সময় সেট থেকে সাবস্ট্রিংটি মুছে দেব (Backtracking)।
 * 
 * Pruning (Optimization): 
 * যদি `বর্তমান ইউনিক সাবস্ট্রিং সংখ্যা + বাকি থাকা অক্ষর সংখ্যা <= এখন পর্যন্ত পাওয়া ম্যাক্সিমাম স্প্লিট` হয়, 
 * তবে আর সামনে না এগিয়ে ব্রেক করব। কারণ প্রতিটি অক্ষরকে আলাদা করলেও আমরা ম্যাক্সিমামটি পার করতে পারব না।
 * 
 * Time Complexity: O(2^N) - সর্বোচ্চ 2^N টি পার্টিশন।
 * Space Complexity: O(N) - সেট এবং রিকার্সন স্ট্যাক।
 */