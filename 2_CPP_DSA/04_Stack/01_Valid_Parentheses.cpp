#include <iostream>
#include <stack>
#include <string>

using namespace std;

class Solution {
public:
    bool isValid(string s) {
        stack<char> st;
        
        // স্ট্রিংয়ের প্রতিটি ক্যারেক্টারের জন্য লুপ চালাচ্ছি
        for (char c : s) {
            // যদি ওপেনিং ব্র্যাকেট পাই, তবে তার ক্লোজিংটা স্ট্যাকে রাখব
            if (c == '(') {
                st.push(')');
            } else if (c == '{') {
                st.push('}');
            } else if (c == '[') {
                st.push(']');
            } 
            // যদি ক্লোজিং ব্র্যাকেট পাই
            else {
                // স্ট্যাক খালি হলে অথবা টপের সাথে না মিললে ইনভ্যালিড
                if (st.empty() || st.top() != c) {
                    return false;
                }
                // মিলে গেলে টপ এলিমেন্ট মুছে ফেলি
                st.pop();
            }
        }
        
        // শেষে স্ট্যাক খালি থাকা মানেই সবগুলো ব্র্যাকেট সঠিকভাবে মিলেছে
        return st.empty();
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    
    // কিছু টেস্ট কেস
    string test1 = "()";
    string test2 = "()[]{}";
    string test3 = "(]";
    string test4 = "([)]";
    string test5 = "{[]}";
    
    cout << "Test 1: " << test1 << " -> " << (sol.isValid(test1) ? "Valid" : "Invalid") << endl; // Valid
    cout << "Test 2: " << test2 << " -> " << (sol.isValid(test2) ? "Valid" : "Invalid") << endl; // Valid
    cout << "Test 3: " << test3 << " -> " << (sol.isValid(test3) ? "Valid" : "Invalid") << endl; // Invalid
    cout << "Test 4: " << test4 << " -> " << (sol.isValid(test4) ? "Valid" : "Invalid") << endl; // Invalid
    cout << "Test 5: " << test5 << " -> " << (sol.isValid(test5) ? "Valid" : "Invalid") << endl; // Valid
    
    return 0;
}



























/*
 * Problem: 20. Valid Parentheses (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের একটি স্ট্রিং দেওয়া আছে যার মধ্যে শুধুমাত্র '(', ')', '{', '}', '[' এবং ']' এই ক্যারেক্টারগুলো আছে। 
 * আমাদের বের করতে হবে যে ব্র্যাকেটগুলো সঠিক অর্ডারে খোলা এবং বন্ধ হয়েছে কি না।
 * স্ট্যাক (Stack) হলো এই ধরনের সমস্যার জন্য সবচেয়ে আদর্শ ডেটা স্ট্রাকচার। কারণ আমরা যেটা সবার শেষে খুলব (LIFO - Last In First Out), সেটা সবার আগেই বন্ধ হতে হবে।
 * 
 * Optimal Approach:
 * ১. আমরা একটি স্ট্যাক (Stack) নেব।
 * ২. স্ট্রিংয়ের প্রতিটি ক্যারেক্টার ধরে ধরে ট্রাভার্স করব।
 * ৩. যদি কোনো ওপেনিং ব্র্যাকেট '(', '{' বা '[' পাই, তবে আমরা স্ট্যাকে তার বিপরীত ক্লোজিং ব্র্যাকেট ')', '}' বা ']' পুশ করব। (এতে করে পরে চেক করা সহজ হবে)।
 * ৪. আর যদি কোনো ক্লোজিং ব্র্যাকেট পাই, তখন চেক করব:
 *    ক. স্ট্যাক কি খালি? (তার মানে অতিরিক্ত ক্লোজিং ব্র্যাকেট আছে)।
 *    খ. স্ট্যাকের টপ (top) এর সাথে কি বর্তমান ব্র্যাকেটটি মিলে? যদি না মিলে, তবে অর্ডার ঠিক নেই (false)।
 *    গ. যদি মিলে যায়, তবে স্ট্যাক থেকে সেই ব্র্যাকেটটি পপ (pop) করে দেব।
 * ৫. পুরো স্ট্রিং শেষে যদি স্ট্যাক সম্পূর্ণ খালি হয়, তবেই স্ট্রিংটি ভ্যালিড।
 * 
 * Time Complexity: O(n) - কারণ আমরা স্ট্রিংটি মাত্র একবার ট্রাভার্স করছি।
 * Space Complexity: O(n) - ওস্ট কেসে (যেমন: "(((((") পুরো স্ট্রিংটাই স্ট্যাকে জমা হতে পারে।
 */