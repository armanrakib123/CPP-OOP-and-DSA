#include <iostream>
#include <string>
#include <stack>

using namespace std;


class Solution {
public:
    int calculate(string s) {
        stack<int> st;
        int result = 0;
        int sign = 1;
        int n = s.length();
        
        for (int i = 0; i < n; i++) {
            char c = s[i];
            
            if (isdigit(c)) {
                // সংখ্যা একাধিক ডিজিটের হতে পারে, তাই পুরো সংখ্যাটা বের করা
                int num = 0;
                while (i < n && isdigit(s[i])) {
                    num = num * 10 + (s[i] - '0');
                    i++;
                }
                i--; // for লুপের i++ এর সাথে ব্যালেন্স করার জন্য
                
                result += (sign * num);
            } 
            else if (c == '+') {
                sign = 1;
            } 
            else if (c == '-') {
                sign = -1;
            } 
            else if (c == '(') {
                // ব্র্যাকেটের আগের result এবং sign সেভ রাখা
                st.push(result);
                st.push(sign);
                
                // নতুন ব্র্যাকেটের জন্য রিসেট
                result = 0;
                sign = 1;
            } 
            else if (c == ')') {
                // ব্র্যাকেট শেষ, এবার আগের ডেটার সাথে বর্তমান result মার্জ করা
                int prevSign = st.top(); st.pop();
                int prevResult = st.top(); st.pop();
                
                result = prevResult + (prevSign * result);
            }
        }
        
        return result;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    cout << "Calculate '1 + 1': " << sol.calculate("1 + 1") << endl; // Output: 2
    cout << "Calculate '(1+(4+5+2)-3)+(6+8)': " << sol.calculate("(1+(4+5+2)-3)+(6+8)") << endl; // Output: 23
    return 0;
}






















/*
 * Problem: 224. Basic Calculator (LeetCode Hard)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি গাণিতিক এক্সপ্রেশন স্ট্রিং দেওয়া আছে যার মধ্যে সংখ্যা, '+', '-', '(', ')' এবং স্পেস থাকতে পারে। 
 * এর মান বের করতে হবে।
 * 
 * Optimal Approach (Stack & Iteration):
 * ব্র্যাকেট থাকলে স্ট্যাক লাগে। 
 * - একটি `result` রাখব যা বর্তমান ব্র্যাকেটের ভেতরের যোগফল ধরে রাখবে।
 * - একটি `sign` রাখব (১ মানে পজিটিভ, -১ মানে নেগেটিভ)।
 * - যখন '(' পাব, তখন আমরা বর্তমান `result` এবং `sign` কে স্ট্যাকে পুশ করে দেব, যাতে ব্র্যাকেটের কাজ শেষ হলে এদের আবার ব্যবহার করতে পারি। 
 *   এবং নতুন ব্র্যাকেটের জন্য result = 0 ও sign = 1 করে দেব।
 * - যখন ')' পাব, তখন বর্তমান ব্র্যাকেটের result এর সাথে স্ট্যাক থেকে sign গুণ করে এবং আগের result যোগ করে দেব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(n) - ব্র্যাকেটের নেস্টিংয়ের উপর নির্ভর করে।
 */