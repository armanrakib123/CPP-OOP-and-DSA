#include <iostream>
#include <string>

using namespace std;


class Solution {
private:
    bool backtrack(int start, unsigned long long prevValue, string& s) {
        if (start == s.length()) return true; // শেষ পর্যন্ত পৌঁছাতে পারলে true
        
        unsigned long long currentVal = 0;
        
        for (int i = start; i < s.length(); i++) {
            currentVal = currentVal * 10 + (s[i] - '0');
            
            // যদি বর্তমান মানটি আগেরটির চেয়ে ঠিক ১ কম হয়
            if (currentVal == prevValue - 1) {
                if (backtrack(i + 1, currentVal, s)) {
                    return true;
                }
            }
        }
        
        return false;
    }

public:
    bool splitString(string s) {
        unsigned long long firstVal = 0;
        
        // প্রথম ভাগটি ফিক্স করা (পুরো স্ট্রিংটি একটি ভাগে নেওয়া যাবে না, তাই s.length() - 1 পর্যন্ত)
        for (int i = 0; i < s.length() - 1; i++) {
            firstVal = firstVal * 10 + (s[i] - '0');
            
            if (backtrack(i + 1, firstVal, s)) {
                return true;
            }
        }
        
        return false;
    }
};

int main() {
    string s = "050043";
    
    Solution sol;
    cout << "Can Split into Descending Consecutive Values? " << (sol.splitString(s) ? "Yes" : "No") << endl; 
    // Output: Yes (5, 4, 3)
    
    return 0;
}






















/*
 * Problem: 1849. Splitting a String Into Descending Consecutive Values (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ডিজিট স্ট্রিং দেওয়া আছে। এটিকে কি এমনভাবে একাধিক ভাগে ভাগ করা যায় যেন 
 * প্রতিটি ভাগ তার আগের ভাগের চেয়ে ঠিক 1 কম হয়? (যেমন: "050043" -> 5, 4, 3)।
 * 
 * Optimal Approach (Backtracking):
 * ১. প্রথমে প্রথম ভাগটি (first number) ফিক্স করতে হবে। এটি স্ট্রিংয়ের শুরু থেকে যেকোনো লেন্থের হতে পারে।
 * ২. প্রথম ভাগটি ফিক্স করার পর, আমরা `backtrack()` কল করে চেক করব বাকি স্ট্রিংটি এই সিকোয়েন্স মেইনটেইন করে কিনা।
 * ৩. `backtrack(start, prevValue)` ফাংশন চেক করবে: `prevValue - 1 == current_value` কিনা।
 * ৪. ওভারফ্লো এড়াতে `unsigned long long` (stoull) ব্যবহার করব।
 * 
 * Time Complexity: O(N^2)
 * Space Complexity: O(N)
 */