#include <iostream>
#include <string>

using namespace std;


class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        // s + s তৈরি করা
        string doubled = s + s;
        // প্রথম এবং শেষ ক্যারেক্টার বাদ দেওয়া
        string modified = doubled.substr(1, doubled.length() - 2);
        
        // modified স্ট্রিংয়ের মধ্যে s আছে কি না চেক করা
        return modified.find(s) != string::npos;
    }
};

int main() {
    Solution sol;
    cout << "Repeated Pattern ('abab'): " << (sol.repeatedSubstringPattern("abab") ? "True" : "False") << endl; // Output: True
    return 0;
}























/*
 * Problem: 459. Repeated Substring Pattern (LeetCode Easy)
 * 
 * Approach & Intuition:
 * চেক করতে হবে একটি স্ট্রিং s কোনো একটি সাব-স্ট্রিংকে একাধিকবার রিপিট করে তৈরি হয়েছে কি না।
 * 
 * Optimal Approach (String Concatenation Trick):
 * যদি আমরা s + s করি এবং সেখান থেকে প্রথম এবং শেষ ক্যারেক্টার বাদ দিই, 
 * তাহলে যদি মূল স্ট্রিং s এই নতুন স্ট্রিংয়ের ভেতরে থাকে, তার মানে হলো s একটি রিপিটেড প্যাটার্ন দিয়ে তৈরি!
 * 
 * Time Complexity: O(n) - ফাইন্ড অপারেশনের উপর নির্ভর করে (KMP হলে O(n), বিল্ট-ইন হলে O(n^2) worst case)।
 * Space Complexity: O(n) - s+s রাখার জন্য।
 */