#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool buddyStrings(string s, string goal) {
        if (s.length() != goal.length()) return false;
        
        // যদি দুটি স্ট্রিং হুবহু এক হয়
        if (s == goal) {
            vector<int> count(26, 0);
            for (char c : s) {
                count[c - 'a']++;
                if (count[c - 'a'] > 1) return true; // একই ক্যারেক্টার ডুপ্লিকেট থাকলে swap করা যাবে
            }
            return false;
        }
        
        vector<int> diffIndices;
        for (int i = 0; i < s.length(); i++) {
            if (s[i] != goal[i]) {
                diffIndices.push_back(i);
            }
        }
        
        // পার্থক্য ঠিক দুটি জায়গায় হতে হবে এবং ক্রস ম্যাচ হতে হবে
        if (diffIndices.size() == 2) {
            int i = diffIndices[0];
            int j = diffIndices[1];
            return s[i] == goal[j] && s[j] == goal[i];
        }
        
        return false;
    }
};

int main() {
    Solution sol;
    cout << "Buddy Strings ('ab', 'ba'): " << (sol.buddyStrings("ab", "ba") ? "True" : "False") << endl; // Output: True
    return 0;
}






















/*
 * Problem: 859. Buddy Strings (LeetCode Easy)
 * 
 * Approach & Intuition:
 * দুটি স্ট্রিং s এবং goal দেওয়া আছে। s এর ঠিক দুটি ক্যারেক্টারের জায়গা অদলবদল (swap) করে goal বানানো গেলে true রিটার্ন করতে হবে।
 * 
 * Optimal Approach:
 * ১. যদি s এবং goal এর সাইজ সমান না হয়, তবে false.
 * ২. যদি s এবং goal হুবহু সমান হয়, তবে s এর মধ্যে কোনো ক্যারেক্টার অন্তত দুবার থাকলে true (কারণ একই ক্যারেক্টার নিজেদের মধ্যে swap করলে স্ট্রিং বদলায় না)।
 * ৩. যদি s এবং goal আলাদা হয়, তবে আমরা দেখব কয়টি জায়গায় পার্থক্য আছে।
 *    পার্থক্য ঠিক ২ জায়গায় থাকতে হবে এবং প্রথম পার্থক্যের ক্যারেক্টারগুলো উল্টোভাবে দ্বিতীয় পার্থক্যে মিলতে হবে।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */