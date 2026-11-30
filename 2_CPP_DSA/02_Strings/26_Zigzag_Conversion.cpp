#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string convert(string s, int numRows) {
        if (numRows == 1 || s.length() <= numRows) return s;
        
        vector<string> rows(numRows);
        int currRow = 0;
        bool goingDown = false;
        
        for (char c : s) {
            rows[currRow] += c;
            
            // দিক পরিবর্তন করার শর্ত
            if (currRow == 0 || currRow == numRows - 1) {
                goingDown = !goingDown; // দিক উল্টে দিলাম
            }
            
            // পরবর্তী সারি নির্ধারণ
            currRow += goingDown ? 1 : -1;
        }
        
        string result = "";
        for (string row : rows) {
            result += row;
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    cout << "Zigzag 'PAYPALISHIRING' (3): " << sol.convert("PAYPALISHIRING", 3) << endl; 
    // Output: "PAHNAPLSIIGYIR"
    return 0;
}





















/*
 * Problem: 6. Zigzag Conversion (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিংকে নির্দিষ্ট সংখ্যক row (সারি) তে Zigzag আকারে লিখে তারপর সারি ধরে পড়তে হবে।
 * 
 * Optimal Approach (Simulate Traversal):
 * আমরা numRows সাইজের একটি array of strings (vector<string>) তৈরি করব (প্রতিটি সারির জন্য একটি)।
 * স্ট্রিংয়ের প্রতিটি ক্যারেক্টারকে আমরা ওপর থেকে নিচে (row++) এবং নিচ থেকে ওপরে (row--) ট্রাভার্স করে সংশ্লিষ্ট সারির স্ট্রিংয়ে যোগ করব।
 * যখন আমরা একদম ওপরে বা একদম নিচে পৌঁছাব, তখন দিক (direction) পরিবর্তন করব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স।
 * Space Complexity: O(n) - নতুন স্ট্রিং বা ভেক্টরে ডেটা রাখার জন্য।
 */