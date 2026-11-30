#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Solution {
private:
    vector<string> pad = {
        "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
    };
    
    void backtrack(int index, string& digits, string& current, vector<string>& result) {
        // Base case: সবগুলো ডিজিট প্রসেস করা হলে
        if (index == digits.length()) {
            result.push_back(current);
            return;
        }
        
        // বর্তমান ডিজিটের সাথে যুক্ত অক্ষরগুলো পাওয়া (যেমন '2' - '0' = 2)
        int digit = digits[index] - '0';
        string letters = pad[digit];
        
        // প্রতিটি অক্ষরের জন্য লুপ
        for (char c : letters) {
            current.push_back(c);
            
            backtrack(index + 1, digits, current, result);
            
            current.pop_back(); // Backtrack
        }
    }

public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        
        vector<string> result;
        string current = "";
        
        backtrack(0, digits, current, result);
        
        return result;
    }
};

int main() {
    string digits = "23";
    
    Solution sol;
    vector<string> res = sol.letterCombinations(digits);
    
    cout << "Letter Combinations:\n";
    for (string s : res) cout << s << " ";
    cout << endl;
    // Output: ad ae af bd be bf cd ce cf
    
    return 0;
}





















/*
 * Problem: 17. Letter Combinations of a Phone Number (LeetCode Medium) - **FAANG Standard**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * পুরনো আমলের কি-প্যাড ফোনের বোতামগুলোতে কিছু অক্ষর লেখা থাকে (যেমন 2 এ "abc", 3 এ "def")।
 * একটি ডিজিট স্ট্রিং দেওয়া থাকলে (যেমন "23"), এই বোতামগুলো টিপে কতগুলো ভিন্ন অক্ষরের কম্বিনেশন তৈরি করা সম্ভব?
 * 
 * Optimal Approach (Backtracking / Recursion):
 * ১. প্রথমে একটি ম্যাপিং (String Array) তৈরি করব যেখানে 0 থেকে 9 পর্যন্ত বোতামগুলোর অক্ষরগুলো রাখা থাকবে।
 * ২. একটি ব্যাকট্র্যাকিং ফাংশন নেব যা `index` (ডিজিট স্ট্রিংয়ের ইনডেক্স) ট্র্যাক করবে।
 * ৩. যখন `index == digits.length()` হবে, তখন আমরা একটি সম্পূর্ণ কম্বিনেশন পেয়ে গেছি।
 * ৪. বর্তমান ডিজিটের সাথে যুক্ত অক্ষরগুলোর ওপর লুপ চালাব এবং প্রতিটি অক্ষরের জন্য `backtrack(index + 1)` কল করব।
 * 
 * Time Complexity: O(4^N * N) - যেখানে N হলো ডিজিট স্ট্রিংয়ের দৈর্ঘ্য। (কারণ 7 এবং 9 এ ৪টি করে অক্ষর আছে)।
 * Space Complexity: O(N) - রিকার্সন স্ট্যাক।
 */