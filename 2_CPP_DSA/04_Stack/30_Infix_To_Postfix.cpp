#include <iostream>
#include <stack>
#include <string>

using namespace std;


class Solution {
private:
    // অপারেটরের প্রায়োরিটি নির্ধারণ করার ফাংশন
    int precedence(char c) {
        if (c == '^') return 3;
        if (c == '*' || c == '/') return 2;
        if (c == '+' || c == '-') return 1;
        return -1;
    }

public:
    string infixToPostfix(string s) {
        stack<char> st;
        string result = "";
        
        for (char c : s) {
            // যদি অ্যালফাবেট বা নাম্বার হয়
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
                result += c;
            } 
            else if (c == '(') {
                st.push(c);
            } 
            else if (c == ')') {
                // '(' না পাওয়া পর্যন্ত পপ করা
                while (!st.empty() && st.top() != '(') {
                    result += st.top();
                    st.pop();
                }
                if (!st.empty()) st.pop(); // '(' পপ করা
            } 
            else { // অপারেটর হলে
                while (!st.empty() && precedence(st.top()) >= precedence(c)) {
                    // '^' এর ক্ষেত্রে Right Associativity রুলস (তবে বেসিক ইমপ্লিমেন্টেশনে এটা দিয়ে কাজ চলে)
                    if (c == '^' && st.top() == '^') break;
                    
                    result += st.top();
                    st.pop();
                }
                st.push(c);
            }
        }
        
        // শেষে স্ট্যাকে থাকা বাকি অপারেটরগুলো রেজাল্টে যোগ করা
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
    string exp = "a+b*(c^d-e)^(f+g*h)-i";
    cout << "Infix:   " << exp << endl;
    cout << "Postfix: " << sol.infixToPostfix(exp) << endl; 
    // Output: abcd^e-fgh*+^*+i-
    return 0;
}


























/*
 * Problem: Infix to Postfix Conversion (DSA Standard Problem)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Infix এক্সপ্রেশন (যেমন: A + B * C) কে Postfix এক্সপ্রেশনে (যেমন: A B C * +) রূপান্তর করতে হবে।
 * 
 * Optimal Approach (Using Stack):
 * ১. আমরা একটি স্ট্যাক ব্যবহার করব অপারেটরগুলো (+, -, *, /, ^) ধরে রাখার জন্য।
 * ২. অপারেটরগুলোর একটি প্রিসিডেন্স (Precedence/অগ্রাধিকার) থাকে: 
 *    ^ (সর্বোচ্চ) > * , / > + , - 
 * ৩. ট্রাভার্স করার সময়:
 *    - যদি ক্যারেক্টারটি অপারেন্ড (A-Z বা a-z বা 0-9) হয়, তবে সরাসরি রেজাল্টে যোগ করব।
 *    - যদি '(' হয়, স্ট্যাকে পুশ করব।
 *    - যদি ')' হয়, তবে স্ট্যাক থেকে পপ করে রেজাল্টে যোগ করব যতক্ষণ না '(' পাওয়া যায়। সবশেষে '(' পপ করে ফেলব।
 *    - যদি অপারেটর হয়, তবে স্ট্যাকের টপে থাকা অপারেটরের প্রিসিডেন্স যদি বর্তমান অপারেটরের চেয়ে বড় বা সমান হয়, 
 *      তবে টপকে পপ করে রেজাল্টে যোগ করব। এরপর বর্তমান অপারেটর পুশ করব। (Exception: '^' রাইট অ্যাসোসিয়েটিভ, তাই এর ক্ষেত্রে সমান হলে পপ হয় না)।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 */