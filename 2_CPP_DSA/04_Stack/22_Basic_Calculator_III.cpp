#include <iostream>
#include <string>
#include <stack>

using namespace std;


class Solution {
private:
    int calculateHelper(const string& s, int& i) {
        stack<int> st;
        char prevOp = '+';
        long long currentNumber = 0;
        int n = s.length();
        
        while (i < n) {
            char c = s[i];
            
            if (isdigit(c)) {
                currentNumber = currentNumber * 10 + (c - '0');
            } 
            else if (c == '(') {
                // ব্র্যাকেট পেলে রিকার্সিভলি ভেতরের অংশ ক্যালকুলেট করা
                i++;
                currentNumber = calculateHelper(s, i);
            }
            
            // যদি অপারেটর হয়, অথবা ব্র্যাকেট শেষ হয়, অথবা স্ট্রিং শেষ হয়
            if (!isdigit(c) && !isspace(c) || i == n - 1) {
                if (prevOp == '+') st.push(currentNumber);
                else if (prevOp == '-') st.push(-currentNumber);
                else if (prevOp == '*') {
                    int top = st.top(); st.pop();
                    st.push(top * currentNumber);
                }
                else if (prevOp == '/') {
                    int top = st.top(); st.pop();
                    st.push(top / currentNumber);
                }
                
                prevOp = c;
                currentNumber = 0;
                
                if (c == ')') {
                    break; // ব্র্যাকেটের কাজ শেষ, বর্তমান লুপ ব্রেক
                }
            }
            i++;
        }
        
        int result = 0;
        while (!st.empty()) {
            result += st.top();
            st.pop();
        }
        return result;
    }

public:
    int calculate(string s) {
        int i = 0;
        return calculateHelper(s, i);
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    cout << "Calculate '2*(5+5*2)/3+(6/2+8)': " << sol.calculate("2*(5+5*2)/3+(6/2+8)") << endl; // Output: 21
    return 0;
}



























/*
 * Problem: 772. Basic Calculator III (LeetCode Hard / Premium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি Basic Calculator I এবং II এর একটি সমন্বয়। 
 * এখানে সংখ্যা, +, -, *, /, (, ) সবকিছু থাকতে পারে।
 * 
 * Optimal Approach (Recursion / Stack):
 * যেহেতু ব্র্যাকেট আছে, আমরা রিকার্শন ব্যবহার করতে পারি। 
 * প্রতিটি ব্র্যাকেটের ভেতরের অংশকে একটি সাব-প্রবলেম হিসেবে ধরে Basic Calculator II এর লজিকেই সমাধান করব।
 * যখন '(' পাব, রিকার্সিভ কল করব, আর ')' পেলে বর্তমান স্কোপের রেজাল্ট রিটার্ন করব।
 * 
 * Time Complexity: O(n) - স্ট্রিং একবার ট্রাভার্স করা হয় (যদিও রিকার্শন, ইনডেক্স পাস বাই রেফারেন্স থাকে)।
 * Space Complexity: O(n) - রিকার্শন স্ট্যাকের জন্য।
 */