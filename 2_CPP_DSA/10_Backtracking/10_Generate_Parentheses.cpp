#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
private:
    void backtrack(int openCount, int closeCount, int n, string current, vector<string>& result) {
        // Base case: যদি n টি ওপেন এবং n টি ক্লোজ ব্র্যাকেট হয়ে যায়
        if (openCount == n && closeCount == n) {
            result.push_back(current);
            return;
        }
        
        // অপশন ১: ওপেনিং ব্র্যাকেট যোগ করা (যদি লিমিট পার না হয়)
        if (openCount < n) {
            backtrack(openCount + 1, closeCount, n, current + '(', result);
        }
        
        // অপশন ২: ক্লোজিং ব্র্যাকেট যোগ করা (যদি ওপেন ব্র্যাকেটের চেয়ে কম থাকে)
        if (closeCount < openCount) {
            backtrack(openCount, closeCount + 1, n, current + ')', result);
        }
    }

public:
    vector<string> generateParenthesis(int n) {
        vector<string> result;
        backtrack(0, 0, n, "", result);
        return result;
    }
};

int main() {
    int n = 3;
    
    Solution sol;
    vector<string> res = sol.generateParenthesis(n);
    
    cout << "Generated Parentheses for n=" << n << ":\n";
    for (string s : res) {
        cout << s << endl;
    }
    // Output:
    // ((()))
    // (()())
    // (())()
    // ()(())
    // ()()()
    
    return 0;
}






















/*
 * Problem: 22. Generate Parentheses (LeetCode Medium) - **FAANG Most Famous Backtracking**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * `n` জোড়া প্যারেন্থেসিস (parentheses) বা ফাস্ট ব্র্যাকেট দেওয়া আছে।
 * এদের সাহায্যে কতগুলো ভ্যালিড (Well-formed) ব্র্যাকেটের কম্বিনেশন তৈরি করা সম্ভব?
 * 
 * Optimal Approach (Backtracking with Counters):
 * একটি ভ্যালিড কম্বিনেশন বানানোর দুটি রুল আছে:
 * ১. ওপেনিং ব্র্যাকেট `(`: আমরা তখনই একটি `(` বসাতে পারব যখন `open_count < n` হবে।
 * ২. ক্লোজিং ব্র্যাকেট `)`: আমরা তখনই একটি `)` বসাতে পারব যখন `close_count < open_count` হবে। (অর্থাৎ, খোলার চেয়ে বেশি বন্ধ করা যাবে না)।
 * ৩. যখন `open_count == n` এবং `close_count == n` হবে, তখন কম্বিনেশনটি ভ্যালিড এবং সম্পূর্ণ।
 * 
 * Time Complexity: O(4^N / sqrt(N)) - এটি Catalan Number এর সাথে সম্পর্কিত।
 * Space Complexity: O(N) - রিকার্সন স্ট্যাক (2N depth)।
 */