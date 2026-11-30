#include <iostream>
#include <string>

using namespace std;


class Solution {
public:
    string removeOuterParentheses(string s) {
        string result = "";
        int depth = 0;
        
        for (char c : s) {
            if (c == '(') {
                depth++;
                // যদি depth 1 হয়, তার মানে এটি সবচেয়ে বাইরের '('
                if (depth > 1) {
                    result += c;
                }
            } else if (c == ')') {
                // যদি depth 1 হয়, তার মানে এটি সবচেয়ে বাইরের ')'
                if (depth > 1) {
                    result += c;
                }
                depth--;
            }
        }
        
        return result;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    cout << "Result of '(()())(())': " << sol.removeOuterParentheses("(()())(())") << endl; // Output: "()()()"
    cout << "Result of '(()(()))': " << sol.removeOuterParentheses("(()(()))") << endl; // Output: "()(())"
    return 0;
}























/*
 * Problem: 1021. Remove Outermost Parentheses (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ব্যালেন্সড প্যারেনথেসিস স্ট্রিং দেওয়া আছে। এটিকে প্রিমিটিভ (primitive) অংশে ভাগ করে তাদের বাইরের প্যারেনথেসিসগুলো মুছে ফেলতে হবে।
 * যেমন: "(()())(())" কে ভাঙলে পাওয়া যায় "(()())" এবং "(())"। বাইরের আবরণ সরালে হয় "()()" এবং "()" -> "()()()"
 * 
 * Optimal Approach (Without Stack - O(1) Space):
 * আমরা ব্র্যাকেটের গভীরতা (depth) কাউন্ট করতে পারি।
 * যখন '(', তখন depth বাড়বে। যদি বাড়ানোর পর depth > 1 হয়, তার মানে এটি আউটারমোস্ট নয়, তাই রেজাল্টে যোগ করব।
 * যখন ')', তখন depth কমবে। কমানোর আগে যদি depth > 1 থাকে, তার মানে এটি আউটারমোস্ট নয়, রেজাল্টে যোগ করব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(1) - এক্সট্রা কোনো স্ট্যাক লাগছে না (রেজাল্ট স্ট্রিং বাদে)।
 */