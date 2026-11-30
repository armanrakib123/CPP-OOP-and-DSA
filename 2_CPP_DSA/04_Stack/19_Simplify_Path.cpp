#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;


class Solution {
public:
    string simplifyPath(string path) {
        vector<string> st; // Stack হিসেবে Vector
        stringstream ss(path);
        string token;
        
        // স্ট্রিংটিকে '/' ডিলিমিটার দিয়ে স্প্লিট করা
        while (getline(ss, token, '/')) {
            if (token == "" || token == ".") {
                continue; // ইগনোর
            } 
            else if (token == "..") {
                if (!st.empty()) {
                    st.pop_back(); // এক ফোল্ডার পেছনে যাওয়া
                }
            } 
            else {
                st.push_back(token); // ফোল্ডারে ঢোকা
            }
        }
        
        // স্ট্যাক থেকে ফাইনাল পাথ তৈরি করা
        string result = "";
        for (string dir : st) {
            result += "/" + dir;
        }
        
        // যদি স্ট্যাক সম্পূর্ণ খালি হয়, তবে রুট ডিরেক্টরি "/" রিটার্ন করতে হবে
        return result.empty() ? "/" : result;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    cout << "Simplify '/home//foo/': " << sol.simplifyPath("/home//foo/") << endl; // Output: "/home/foo"
    cout << "Simplify '/a/./b/../../c/': " << sol.simplifyPath("/a/./b/../../c/") << endl; // Output: "/c"
    return 0;
}



























/*
 * Problem: 71. Simplify Path (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * লিনাক্স বা ইউনিক্স (Unix) স্টাইলের একটি এবসলিউট পাথ (Absolute Path) দেওয়া আছে। এটিকে ছোট বা সিমপ্লিফাই করতে হবে।
 * রুলস:
 * - "." মানে হলো কারেন্ট ডিরেক্টরি (ইগনোর করতে হবে)।
 * - ".." মানে হলো আগের ডিরেক্টরিতে ফিরে যাওয়া (স্ট্যাক থেকে পপ করতে হবে)।
 * - ডাবল স্ল্যাশ "//" কে একটি স্ল্যাশ "/" এ পরিণত করতে হবে।
 * - সবশেষে কোনো ডিরেক্টরি থাকলে আউটপুটে দেখাতে হবে।
 * 
 * Optimal Approach (Using Stack / Vector as Stack):
 * প্রথমে স্ট্রিংটিকে স্ল্যাশ ('/') দিয়ে আলাদা (split) করে ফেলব।
 * এরপর প্রতিটি অংশের জন্য:
 * - যদি অংশটি ফাঁকা বা "." হয়, তবে ইগনোর করব।
 * - যদি ".." হয়, তবে স্ট্যাক খালি না থাকলে পপ (pop) করব।
 * - অন্যথায় ডিরেক্টরির নাম হলে স্ট্যাকে পুশ করব।
 * সবশেষে স্ট্যাকে থাকা নামগুলোকে '/' দিয়ে জোড়া লাগিয়ে দেব।
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 */