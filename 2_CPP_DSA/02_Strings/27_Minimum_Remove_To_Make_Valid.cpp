#include <iostream>
#include <string>
#include <stack>

using namespace std;

class Solution {
public:
    string minRemoveToMakeValid(string s) {
        stack<int> st; // '(' এর ইনডেক্স রাখার জন্য
        
        for (int i = 0; i < s.length(); i++) {
            if (s[i] == '(') {
                st.push(i);
            } else if (s[i] == ')') {
                if (!st.empty()) {
                    st.pop(); // একটি ভ্যালিড জোড়া পাওয়া গেল
                } else {
                    s[i] = '*'; // অতিরিক্ত ')', ইনভ্যালিড মার্ক করলাম
                }
            }
        }
        
        // স্ট্যাকে থেকে যাওয়া '(' গুলোও ইনভ্যালিড
        while (!st.empty()) {
            s[st.top()] = '*';
            st.pop();
        }
        
        string result = "";
        for (char c : s) {
            if (c != '*') {
                result += c;
            }
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    cout << "Min Remove 'lee(t(c)o)de)': " << sol.minRemoveToMakeValid("lee(t(c)o)de)") << endl; 
    // Output: "lee(t(c)o)de"
    return 0;
}




























/*
 * Problem: 1249. Minimum Remove to Make Valid Parentheses (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিং দেওয়া আছে যেখানে অক্ষর এবং '(' ও ')' ব্র্যাকেট আছে। 
 * কিছু ইনভ্যালিড ব্র্যাকেট মুছে ফেলে স্ট্রিংটিকে ভ্যালিড করতে হবে।
 * 
 * Optimal Approach (Stack & Two Pass):
 * আমরা একটি স্ট্যাক ব্যবহার করে '(' এর ইনডেক্সগুলো মনে রাখব।
 * যদি ')' পাই এবং স্ট্যাক খালি থাকে, তার মানে এই ')' টি ইনভ্যালিড, এটিকে আমরা স্ট্রিংয়ে একটি স্পেশাল ক্যারেক্টার (যেমন '*') দিয়ে মার্ক করব।
 * আর যদি স্ট্যাক খালি না থাকে, তবে স্ট্যাক থেকে একটি '(' বের করে আনব (ম্যাচ হয়েছে)।
 * পুরো স্ট্রিং ট্রাভার্স শেষে স্ট্যাকে যে '(' গুলো থেকে যাবে, সেগুলোও ইনভ্যালিড। সেগুলোকে '*' দিয়ে মার্ক করব।
 * সবশেষে, স্ট্রিং থেকে '*' গুলো মুছে ফেললেই ভ্যালিড স্ট্রিং পেয়ে যাব।
 * 
 * Time Complexity: O(n) - দুবার ট্রাভার্স।
 * Space Complexity: O(n) - স্ট্যাকের জন্য।
 */