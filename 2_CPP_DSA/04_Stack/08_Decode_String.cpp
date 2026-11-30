#include <iostream>
#include <string>
#include <stack>
#include <cctype>

using namespace std;

class Solution {
public:
    string decodeString(string s) {
        stack<int> countStack;
        stack<string> stringStack;
        
        string currentString = "";
        int currentNumber = 0;
        
        for (char c : s) {
            if (isdigit(c)) {
                // সংখ্যা একাধিক ডিজিটের হতে পারে, যেমন "12"
                currentNumber = currentNumber * 10 + (c - '0');
            } 
            else if (c == '[') {
                // বর্তমান ডেটা স্ট্যাকে সেভ করা এবং নতুন কাজের জন্য রিসেট করা
                countStack.push(currentNumber);
                stringStack.push(currentString);
                
                currentNumber = 0;
                currentString = "";
            } 
            else if (c == ']') {
                // স্ট্যাক থেকে ডেটা বের করে প্রসেস করা
                int repeatTimes = countStack.top(); countStack.pop();
                string prevString = stringStack.top(); stringStack.pop();
                
                // বর্তমান স্ট্রিংটিকে repeatTimes বার তৈরি করা
                string temp = "";
                for (int i = 0; i < repeatTimes; i++) {
                    temp += currentString;
                }
                
                // আগের স্ট্রিংয়ের সাথে যোগ করা
                currentString = prevString + temp;
            } 
            else {
                // সাধারণ লেটার হলে যোগ করতে থাকা
                currentString += c;
            }
        }
        
        return currentString;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    cout << "Decoded '3[a]2[bc]': " << sol.decodeString("3[a]2[bc]") << endl; // Output: aaabcbc
    cout << "Decoded '3[a2[c]]': " << sol.decodeString("3[a2[c]]") << endl;   // Output: accaccacc
    return 0;
}






















/*
 * Problem: 394. Decode String (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * (Note: এই সমস্যাটি Strings চ্যাপ্টারেও ছিল, তবে এটি Stack এর একটি অত্যন্ত ক্ল্যাসিক (Classic) প্রশ্ন।)
 * এনকোড করা স্ট্রিং যেমন: "3[a2[c]]" কে ডিকোড করে "accaccacc" বানাতে হবে। 
 * সংখ্যা নির্দেশ করে ভেতরের স্ট্রিংটি কতবার রিপিট হবে। 
 * যেহেতু এখানে নেস্টেড (Nested) ব্র্যাকেট থাকতে পারে, তাই Stack হলো এটি সমাধানের একমাত্র সহজ পথ।
 * 
 * Optimal Approach (Two Stacks):
 * ১. `countStack`: এটি শুধু সংখ্যাগুলো (repeat times) মনে রাখবে।
 * ২. `stringStack`: এটি '[' পাওয়ার আগ পর্যন্ত তৈরি হওয়া স্ট্রিংটিকে মনে রাখবে।
 * যখন আমরা কোনো ডিজিট পাব, সেটি দিয়ে সংখ্যা বানাব।
 * যখন '[' পাব, তখন বর্তমান সংখ্যাটি এবং বর্তমান স্ট্রিংটিকে স্ট্যাকে রেখে নতুন স্ট্রিং তৈরি শুরু করব।
 * যখন ']' পাব, তখন স্ট্যাক থেকে আগের স্ট্রিং এবং সংখ্যা বের করে বর্তমান স্ট্রিংটিকে গুণ করে জোড়া লাগাব।
 * 
 * Time Complexity: O(n * k) - যেখানে n হলো স্ট্রিং সাইজ এবং k হলো সর্বোচ্চ কাউন্ট।
 * Space Complexity: O(n) - স্ট্যাকের জন্য।
 */