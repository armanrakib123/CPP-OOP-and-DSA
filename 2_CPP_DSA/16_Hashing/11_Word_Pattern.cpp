#include <iostream>
#include <string>
#include <unordered_map>
#include <sstream>
#include <vector>

using namespace std;


class Solution {
public:
    bool wordPattern(string pattern, string s) {
        vector<string> words;
        stringstream ss(s);
        string word;
        
        // স্ট্রিং থেকে স্পেস দিয়ে শব্দগুলো আলাদা করা
        while (ss >> word) {
            words.push_back(word);
        }
        
        if (pattern.length() != words.size()) return false;
        
        unordered_map<char, string> charToWord;
        unordered_map<string, char> wordToChar;
        
        for (int i = 0; i < pattern.length(); i++) {
            char c = pattern[i];
            string w = words[i];
            
            // char -> word ম্যাপিং চেক
            if (charToWord.find(c) != charToWord.end()) {
                if (charToWord[c] != w) return false;
            } else {
                charToWord[c] = w;
            }
            
            // word -> char ম্যাপিং চেক
            if (wordToChar.find(w) != wordToChar.end()) {
                if (wordToChar[w] != c) return false;
            } else {
                wordToChar[w] = c;
            }
        }
        
        return true;
    }
};

int main() {
    string pattern = "abba";
    string s = "dog cat cat dog";
    
    Solution sol;
    cout << "Is Word Pattern? " << (sol.wordPattern(pattern, s) ? "Yes" : "No") << endl; 
    // Output: Yes
    
    return 0;
}


























/*
 * Problem: 290. Word Pattern (LeetCode Easy) - **FAANG Bi-directional Hash Map**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি `pattern` এবং একটি স্ট্রিং `s` (যেটিতে অনেকগুলো শব্দ স্পেস দিয়ে আলাদা করা) দেওয়া আছে। 
 * আপনাকে বের করতে হবে প্যাটার্নটি এবং শব্দগুলোর মধ্যে ফুল (full) ম্যাচ আছে কিনা (Bi-directional mapping)।
 * উদাহরণ: pattern = "abba", s = "dog cat cat dog" -> True
 *         pattern = "abba", s = "dog cat cat fish" -> False
 * 
 * Optimal Approach (Two Hash Maps):
 * এটি হুবহু "Isomorphic Strings" এর মতো প্রবলেম। পার্থক্য হলো এখানে একটি স্ট্রিং এবং একটি শব্দের লিস্ট মেলাতে হবে।
 * ১. প্রথমে `stringstream` ব্যবহার করে `s` থেকে শব্দগুলো আলাদা করে একটি ভেক্টরে (`words`) রাখব।
 * ২. যদি `pattern.length()` এবং `words.size()` সমান না হয়, তবে আগেই `false` রিটার্ন করব।
 * ৩. দুটি ম্যাপ নেব: `charToWord` (অক্ষর থেকে শব্দের ম্যাপিং) এবং `wordToChar` (শব্দ থেকে অক্ষরের ম্যাপিং)।
 * ৪. লুপ চালিয়ে চেক করব: 
 *    - যদি বর্তমান অক্ষর আগে থেকেই ম্যাপে থাকে, তবে দেখব সেটি কি বর্তমান শব্দের সাথেই ম্যাপ করা?
 *    - যদি বর্তমান শব্দ আগে থেকেই দ্বিতীয় ম্যাপে থাকে, তবে দেখব সেটি কি বর্তমান অক্ষরের সাথেই ম্যাপ করা?
 * ৫. যদি কোনো অসামঞ্জস্য (mismatch) পাওয়া যায়, তবে `false`। নইলে ম্যাপে সেভ করব।
 * 
 * Time Complexity: O(N) - যেখানে N হলো s এর দৈর্ঘ্য।
 * Space Complexity: O(N) - ম্যাপ এবং শব্দের ভেক্টরের জন্য।
 */