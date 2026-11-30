#include <iostream>
#include <string>
#include <stack>

using namespace std;

class Solution {
public:
    string decodeString(string s) {
        stack<int> counts;
        stack<string> strings;
        
        string currentString = "";
        int currentCount = 0;
        
        for (char c : s) {
            if (isdigit(c)) {
                // সংখ্যা একাধিক ডিজিটের হতে পারে, যেমন 12
                currentCount = currentCount * 10 + (c - '0');
            } 
            else if (c == '[') {
                // স্ট্যাকে বর্তমান ডেটা সেভ করে নতুন কাজের জন্য রিসেট করছি
                counts.push(currentCount);
                strings.push(currentString);
                currentCount = 0;
                currentString = "";
            } 
            else if (c == ']') {
                // স্ট্যাক থেকে বের করে কাজ করছি
                int repeatTimes = counts.top();
                counts.pop();
                string prevString = strings.top();
                strings.pop();
                
                // বর্তমান স্ট্রিংটিকে repeatTimes বার যোগ করছি
                for (int i = 0; i < repeatTimes; i++) {
                    prevString += currentString;
                }
                
                // বর্তমান স্ট্রিংটিকে আপডেট করছি
                currentString = prevString;
            } 
            else {
                // সাধারণ ক্যারেক্টার হলে শুধু যোগ করছি
                currentString += c;
            }
        }
        
        return currentString;
    }
};

int main() {
    Solution sol;
    cout << "Decoded: " << sol.decodeString("3[a]2[bc]") << endl; // Output: aaabcbc
    return 0;
}
























/*
 * Problem: 394. Decode String (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি এনকোডেড (encoded) স্ট্রিং দেওয়া আছে যেমন "3[a]2[bc]"। এটিকে ডিকোড করে "aaabcbc" বানাতে হবে।
 * 
 * Optimal Approach (Stack):
 * যখনই আমরা '[' পাব, তখন তার আগের সংখ্যাটি এবং আগের স্ট্রিংটি স্ট্যাকে পুশ করব।
 * এরপর নতুন একটি সাব-স্ট্রিং তৈরি করা শুরু করব।
 * যখনই ']' পাব, আমরা স্ট্যাক থেকে সংখ্যাটি বের করে বর্তমান সাব-স্ট্রিংটিকে ততবার গুণ (repeat) করব 
 * এবং স্ট্যাক থেকে আগের স্ট্রিংটি বের করে তার সাথে এই নতুন রিপিটেড স্ট্রিংটি যোগ করব।
 * 
 * Time Complexity: O(n) - যেখানে n হলো ডিকোড করা ফাইনাল স্ট্রিংয়ের সাইজ (বা ওস্ট কেসে O(maxK * n))।
 * Space Complexity: O(n) - স্ট্যাকের জন্য।
 */