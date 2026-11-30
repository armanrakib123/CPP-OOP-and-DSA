#include <iostream>
#include <string>
#include <vector>

using namespace std;


class Solution {
public:
    int firstUniqChar(string s) {
        vector<int> count(26, 0);
        
        // ১. ফ্রিকোয়েন্সি গোনা
        for (char c : s) {
            count[c - 'a']++;
        }
        
        // ২. প্রথম ইউনিক অক্ষর খোঁজা
        for (int i = 0; i < s.length(); i++) {
            if (count[s[i] - 'a'] == 1) {
                return i;
            }
        }
        
        return -1;
    }
};

int main() {
    string s = "leetcode";
    string s2 = "loveleetcode";
    
    Solution sol;
    cout << "First unique character index for 'leetcode': " << sol.firstUniqChar(s) << endl; 
    // Output: 0 ('l')
    
    cout << "First unique character index for 'loveleetcode': " << sol.firstUniqChar(s2) << endl; 
    // Output: 2 ('v')
    
    return 0;
}


























/*
 * Problem: 387. First Unique Character in a String (LeetCode Easy) - **FAANG Simple Hashing**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে। এর মধ্যে প্রথম যে অক্ষরটি রিপিট হয়নি (non-repeating/unique), 
 * তার ইনডেক্স রিটার্ন করতে হবে। যদি এমন কোনো অক্ষর না থাকে, তবে -1 রিটার্ন করো।
 * 
 * Optimal Approach (Frequency Array):
 * ১. যেহেতু স্ট্রিংয়ে শুধু ছোট হাতের ইংরেজি অক্ষর (lowercase letters) আছে, 
 *    তাই Hash Map এর বদলে একটি 26 সাইজের `count` অ্যারে ব্যবহার করব (এটি অনেক দ্রুত)।
 * ২. প্রথম লুপে স্ট্রিংয়ের প্রতিটি অক্ষরের ফ্রিকোয়েন্সি (count) গুনব।
 * ৩. দ্বিতীয় লুপে স্ট্রিংটি আবার শুরু থেকে স্ক্যান করব 
 *    এবং চেক করব কোন অক্ষরের ফ্রিকোয়েন্সি ঠিক 1।
 * ৪. যে অক্ষরের ফ্রিকোয়েন্সি 1 পাব, সেটিই প্রথম ইউনিক অক্ষর। তার ইনডেক্স রিটার্ন করব।
 * ৫. পুরো লুপ শেষে কিছু না পেলে -1।
 * 
 * Time Complexity: O(N) - স্ট্রিংটি 2 বার স্ক্যান করা হবে।
 * Space Complexity: O(1) - 26 সাইজের ফিক্সড অ্যারে।
 */