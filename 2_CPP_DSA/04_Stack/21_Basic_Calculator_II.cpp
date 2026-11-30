#include <iostream>
#include <string>
#include <stack>

using namespace std;


class Solution {
public:
    int calculate(string s) {
        stack<int> st;
        char prevOp = '+';
        long long currentNumber = 0;
        int n = s.length();
        
        for (int i = 0; i < n; i++) {
            char c = s[i];
            
            if (isdigit(c)) {
                currentNumber = currentNumber * 10 + (c - '0');
            }
            
            // যদি ক্যারেক্টারটি অপারেটর হয় অথবা স্ট্রিংয়ের একদম শেষ ক্যারেক্টার হয়
            if (!isdigit(c) && !isspace(c) || i == n - 1) {
                if (prevOp == '+') {
                    st.push(currentNumber);
                } else if (prevOp == '-') {
                    st.push(-currentNumber);
                } else if (prevOp == '*') {
                    int top = st.top(); st.pop();
                    st.push(top * currentNumber);
                } else if (prevOp == '/') {
                    int top = st.top(); st.pop();
                    st.push(top / currentNumber);
                }
                
                // নতুন অপারেটর সেভ করা এবং বর্তমান সংখ্যা রিসেট করা
                prevOp = c;
                currentNumber = 0;
            }
        }
        
        // স্ট্যাকের সব ভ্যালু যোগ করা
        int result = 0;
        while (!st.empty()) {
            result += st.top();
            st.pop();
        }
        
        return result;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    cout << "Calculate '3+2*2': " << sol.calculate("3+2*2") << endl; // Output: 7
    cout << "Calculate ' 3/2 ': " << sol.calculate(" 3/2 ") << endl; // Output: 1
    return 0;
}























/*
 * Problem: 227. Basic Calculator II (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি গাণিতিক এক্সপ্রেশন দেওয়া আছে যাতে সংখ্যা, '+', '-', '*', '/' থাকতে পারে। 
 * এখানে কোনো ব্র্যাকেট নেই, তবে গুণের (*) এবং ভাগের (/) কাজ যোগ (+) বা বিয়োগের (-) আগে করতে হবে (BODMAS রুল)।
 * 
 * Optimal Approach (Using Stack):
 * আমরা একটি স্ট্যাক ব্যবহার করব যা শুধুমাত্র যোগ করার জন্য সংখ্যাগুলো ধরে রাখবে।
 * - যদি আগের অপারেটর '+' হয়, সংখ্যাটি স্ট্যাকে পুশ করব।
 * - যদি আগের অপারেটর '-' হয়, সংখ্যাটি নেগেটিভ করে স্ট্যাকে পুশ করব।
 * - যদি আগের অপারেটর '*' হয়, তবে স্ট্যাকের টপ এলিমেন্টের সাথে বর্তমান সংখ্যা গুণ করে আবার পুশ করব।
 * - যদি আগের অপারেটর '/' হয়, তবে স্ট্যাকের টপ এলিমেন্টকে বর্তমান সংখ্যা দিয়ে ভাগ করে আবার পুশ করব।
 * সবশেষে স্ট্যাকের সব সংখ্যা যোগ করলেই ফাইনাল রেজাল্ট পাওয়া যাবে।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 */