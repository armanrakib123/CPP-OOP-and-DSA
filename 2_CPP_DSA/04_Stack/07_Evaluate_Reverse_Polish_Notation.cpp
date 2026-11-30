#include <iostream>
#include <vector>
#include <string>
#include <stack>

using namespace std;

class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        stack<int> st;
        
        for (string token : tokens) {
            // যদি অপারেটর হয়
            if (token == "+" || token == "-" || token == "*" || token == "/") {
                // স্ট্যাক থেকে দুটি ভ্যালু বের করা
                int b = st.top(); st.pop();
                int a = st.top(); st.pop();
                
                // ক্যালকুলেট করে পুশ করা
                if (token == "+") st.push(a + b);
                else if (token == "-") st.push(a - b);
                else if (token == "*") st.push(a * b);
                else if (token == "/") st.push(a / b);
            } 
            else {
                // সংখ্যা হলে পুশ করা (string to integer conversion)
                st.push(stoi(token));
            }
        }
        
        return st.top(); // ফাইনাল রেজাল্ট
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    
    vector<string> tokens1 = {"2", "1", "+", "3", "*"};
    cout << "Result 1: " << sol.evalRPN(tokens1) << endl; // Output: 9 ((2 + 1) * 3)
    
    vector<string> tokens2 = {"4", "13", "5", "/", "+"};
    cout << "Result 2: " << sol.evalRPN(tokens2) << endl; // Output: 6 (4 + (13 / 5))
    
    return 0;
}

























/*
 * Problem: 150. Evaluate Reverse Polish Notation (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Reverse Polish Notation (RPN) বা Postfix Notation হলো গাণিতিক এক্সপ্রেশন লেখার এমন একটি পদ্ধতি যেখানে অপারেটর (+, -, *, /) অপারেন্ডের পরে বসে।
 * যেমন: "2 1 +" মানে হলো (2 + 1)।
 * আমাদের একটি স্ট্রিং অ্যারে দেওয়া আছে যা একটি RPN এক্সপ্রেশন, আমাদের এর মান বের করতে হবে।
 * 
 * Optimal Approach (Using Stack):
 * ১. আমরা একটি স্ট্যাক নেব।
 * ২. অ্যারের প্রতিটি এলিমেন্ট লুপ করব।
 * ৩. যদি এলিমেন্টটি কোনো সংখ্যা হয়, তবে সেটি স্ট্যাকে পুশ (push) করব।
 * ৪. যদি এলিমেন্টটি কোনো অপারেটর (+, -, *, /) হয়, তবে স্ট্যাক থেকে ওপরের দুটি সংখ্যা পপ (pop) করব।
 *    - প্রথম পপ করা সংখ্যাটি হবে দ্বিতীয় অপারেন্ড (b)।
 *    - দ্বিতীয় পপ করা সংখ্যাটি হবে প্রথম অপারেন্ড (a)।
 *    - তারপর a (operator) b ক্যালকুলেট করে রেজাল্টটি আবার স্ট্যাকে পুশ করব।
 * ৫. সবশেষে স্ট্যাকে একটিমাত্র সংখ্যাই থাকবে, সেটিই হলো আমাদের উত্তর।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স।
 * Space Complexity: O(n) - স্ট্যাকের জন্য।
 */