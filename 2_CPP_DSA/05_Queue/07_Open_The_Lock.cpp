#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_set>

using namespace std;


class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        // দ্রুত খোজার জন্য deadends গুলোকে একটি Set এ নিয়ে নিচ্ছি
        unordered_set<string> deadSet(deadends.begin(), deadends.end());
        
        // শুরুতেই যদি 0000 ডেডএন্ড হয়, তবে খোলার উপায় নেই
        if (deadSet.count("0000")) return -1;
        
        queue<pair<string, int>> q; // {combination, steps}
        unordered_set<string> visited; // লুপ এড়ানোর জন্য
        
        q.push({"0000", 0});
        visited.insert("0000");
        
        while (!q.empty()) {
            auto current = q.front();
            q.pop();
            
            string currentLock = current.first;
            int steps = current.second;
            
            if (currentLock == target) {
                return steps; // টার্গেটে পৌঁছে গেছি
            }
            
            // ৪টি চাকার প্রতিটির জন্য
            for (int i = 0; i < 4; i++) {
                char c = currentLock[i];
                
                // একবার সামনে ঘোরানো (e.g., '1' -> '2', '9' -> '0')
                string up = currentLock;
                up[i] = (c == '9') ? '0' : c + 1;
                if (!visited.count(up) && !deadSet.count(up)) {
                    q.push({up, steps + 1});
                    visited.insert(up);
                }
                
                // একবার পেছনে ঘোরানো (e.g., '2' -> '1', '0' -> '9')
                string down = currentLock;
                down[i] = (c == '0') ? '9' : c - 1;
                if (!visited.count(down) && !deadSet.count(down)) {
                    q.push({down, steps + 1});
                    visited.insert(down);
                }
            }
        }
        
        return -1; // যদি টার্গেটে পৌঁছানো না যায়
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<string> deadends = {"0201","0101","0102","1212","2002"};
    string target = "0202";
    cout << "Min Steps to Open: " << sol.openLock(deadends, target) << endl; // Output: 6
    
    return 0;
}


























/*
 * Problem: 752. Open the Lock (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ৪ ডিজিটের কম্বিনেশন লক আছে (0000 থেকে শুরু)। প্রতিটি চাকায় 0-9 পর্যন্ত সংখ্যা আছে।
 * আমরা প্রতিটি চাকাকে এক ঘর সামনে বা পেছনে ঘোরাতে পারি (যেমন 0 থেকে 1 বা 0 থেকে 9)।
 * কিছু 'deadends' দেওয়া আছে, যেগুলোতে গেলে লক আটকে যাবে।
 * আমাদের "0000" থেকে "target" এ যাওয়ার সবচেয়ে ছোট (Shortest) পথ বা স্টেপ সংখ্যা বের করতে হবে।
 * 
 * Optimal Approach (BFS - Breadth First Search):
 * "Shortest Path" বের করার সবচেয়ে সেরা উপায় হলো BFS, আর BFS সবসময় Queue দিয়ে করা হয়।
 * আমরা "0000" থেকে শুরু করে প্রতি ধাপে ৪টি চাকার প্রতিটিকে একবার সামনে (+1) এবং একবার পেছনে (-1) ঘুরিয়ে ৮টি নতুন কম্বিনেশন পাব।
 * যদি নতুন কম্বিনেশনটি আগে ভিজিট করা না হয় এবং deadends এ না থাকে, তবে সেটিকে Queue তে পুশ করব।
 * লেভেল বাই লেভেল (Level by Level) খুঁজব। যখনই টার্গেট পেয়ে যাব, তখন ওই লেভেলের স্টেপ সংখ্যা রিটার্ন করব।
 * 
 * Time Complexity: O(10^4) বা O(1) - কারণ সর্বোচ্চ কম্বিনেশন 10000 টি হতে পারে। 
 * Space Complexity: O(10^4) - Queue এবং HashSet এর জন্য।
 */