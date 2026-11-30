#include <iostream>
#include <string>
#include <stack>

using namespace std;


class Solution {
public:
    int scoreOfParentheses(string s) {
        stack<int> st;
        st.push(0); // রুট স্কোপ
        
        for (char c : s) {
            if (c == '(') {
                // নতুন স্কোপ শুরু
                st.push(0);
            } else {
                // স্কোপ শেষ
                int currentScore = st.top();
                st.pop(); // বর্তমান স্কোপ রিমুভ
                
                // ক্যালকুলেশন
                int score = max(2 * currentScore, 1);
                
                // আগের স্কোপের সাথে যোগ
                st.top() += score;
            }
        }
        
        return st.top(); // ফাইনাল স্কোর
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    cout << "Score of '()': " << sol.scoreOfParentheses("()") << endl;       // Output: 1
    cout << "Score of '(())': " << sol.scoreOfParentheses("(())") << endl;   // Output: 2
    cout << "Score of '()()': " << sol.scoreOfParentheses("()()") << endl;   // Output: 2
    cout << "Score of '(()(()))': " << sol.scoreOfParentheses("(()(()))") << endl; // Output: 6
    return 0;
}























/*
 * Problem: 856. Score of Parentheses (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ব্যালেন্সড প্যারেনথেসিস স্ট্রিং দেওয়া আছে। 
 * - "()" এর স্কোর 1।
 * - AB (দুটি পাশাপাশি) এর স্কোর A + B।
 * - (A) এর স্কোর 2 * A।
 * 
 * Optimal Approach (Using Stack):
 * আমরা একটি স্ট্যাক ব্যবহার করব স্কোরের হিসাব রাখতে। 
 * শুরুতে স্ট্যাকে 0 রাখব, যা বাইরের স্কোপের স্কোর নির্দেশ করে।
 * - যখন '(' পাব, তখন নতুন একটি স্কোপ তৈরি হয়, তাই স্ট্যাকে 0 পুশ করব।
 * - যখন ')' পাব, তখন স্কোপ শেষ হয়। আমরা স্ট্যাক থেকে বর্তমান স্কোপের স্কোর পপ করব।
 *   যদি সেটি 0 হয় (মানে এটি "()"), তবে স্কোর হবে 1।
 *   আর যদি 0 এর বেশি হয় (মানে এটি "(A)"), তবে স্কোর হবে 2 * A।
 *   এই নতুন স্কোরটিকে আমরা আগের স্কোপের (স্ট্যাকের বর্তমান টপ) সাথে যোগ করব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 */