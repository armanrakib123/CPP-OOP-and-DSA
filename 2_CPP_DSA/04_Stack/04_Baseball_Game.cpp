#include <iostream>
#include <stack>
#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    int calPoints(vector<string>& operations) {
        stack<int> st;
        
        for (string op : operations) {
            if (op == "C") {
                // আগের স্কোর বাতিল
                if (!st.empty()) st.pop();
            } 
            else if (op == "D") {
                // আগের স্কোরের দ্বিগুণ
                if (!st.empty()) st.push(st.top() * 2);
            } 
            else if (op == "+") {
                // আগের দুটি স্কোরের যোগফল
                if (st.size() >= 2) {
                    int top1 = st.top(); st.pop();
                    int top2 = st.top();
                    int sum = top1 + top2;
                    
                    // স্ট্যাকে পুনরায় রাখা
                    st.push(top1);
                    st.push(sum);
                }
            } 
            else {
                // সাধারণ সংখ্যা হলে (string to integer)
                st.push(stoi(op));
            }
        }
        
        // শেষে স্ট্যাকের সব ভ্যালু যোগ করা
        int totalScore = 0;
        while (!st.empty()) {
            totalScore += st.top();
            st.pop();
        }
        
        return totalScore;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<string> ops = {"5", "2", "C", "D", "+"};
    cout << "Total Score: " << sol.calPoints(ops) << endl; 
    // Explanation:
    // 5 -> [5]
    // 2 -> [5, 2]
    // C -> [5] (2 cancel)
    // D -> [5, 10] (5*2)
    // + -> [5, 10, 15] (5+10)
    // Total: 5 + 10 + 15 = 30
    
    return 0;
}
























/*
 * Problem: 682. Baseball Game (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বেসবল গেমের কিছু নিয়ম (rules) দেওয়া আছে একটি স্ট্রিং অ্যারে হিসেবে।
 * ১. Integer x: নতুন স্কোর x রেকর্ড করতে হবে।
 * ২. "+": আগের দুটি স্কোরের যোগফল রেকর্ড করতে হবে।
 * ৩. "D": আগের স্কোরটির দ্বিগুণ (double) রেকর্ড করতে হবে।
 * ৪. "C": আগের স্কোরটি বাতিল (cancel) করে মুছে ফেলতে হবে।
 * আমাদের কাজ হলো সবশেষে মোট স্কোরের যোগফল বের করা।
 * 
 * Optimal Approach (Using Stack):
 * যেহেতু আমাদের বারবার "আগের স্কোর" (previous score) নিয়ে কাজ করতে হচ্ছে, তাই Stack হলো সবচেয়ে উপযুক্ত।
 * আমরা স্ট্রিং অ্যারেটি ট্রাভার্স করব:
 * - "C" পেলে স্ট্যাক থেকে pop করব।
 * - "D" পেলে স্ট্যাকের top এর সাথে 2 গুণ করে push করব।
 * - "+" পেলে স্ট্যাক থেকে top দুটি এলিমেন্ট বের করে যোগ করব, তারপর আবার এলিমেন্টগুলো (এবং নতুন যোগফল) স্ট্যাকে রাখব।
 * - সংখ্যা পেলে সরাসরি integer এ কনভার্ট (stoi) করে push করব।
 * সবশেষে স্ট্যাকে থাকা সবগুলো সংখ্যা যোগ করে রিটার্ন করব।
 * 
 * Time Complexity: O(n) - যেখানে n হলো স্ট্রিং অ্যারের সাইজ।
 * Space Complexity: O(n) - স্ট্যাকের জন্য।
 */