#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <queue>

using namespace std;


class Solution {
private:
    bool isValid(string s) {
        int count = 0;
        for (char c : s) {
            if (c == '(') count++;
            else if (c == ')') {
                count--;
                if (count < 0) return false;
            }
        }
        return count == 0;
    }

public:
    vector<string> removeInvalidParentheses(string s) {
        vector<string> result;
        unordered_set<string> visited;
        queue<string> q;
        
        q.push(s);
        visited.insert(s);
        bool found = false;
        
        while (!q.empty()) {
            string curr = q.front();
            q.pop();
            
            // যদি ভ্যালিড হয়, তবে রেজাল্টে যোগ করো
            if (isValid(curr)) {
                result.push_back(curr);
                found = true;
            }
            
            // যদি একটি ভ্যালিড স্ট্রিং ওই লেভেলে পাওয়া যায়, তবে আর ছোট স্ট্রিং বানানোর দরকার নেই
            if (found) continue;
            
            // স্ট্রিংয়ের প্রতিটি ব্র্যাকেট মুছে নতুন স্ট্রিং তৈরি করা
            for (int i = 0; i < curr.length(); i++) {
                if (curr[i] != '(' && curr[i] != ')') continue;
                
                string nextStr = curr.substr(0, i) + curr.substr(i + 1);
                
                if (visited.find(nextStr) == visited.end()) {
                    q.push(nextStr);
                    visited.insert(nextStr);
                }
            }
        }
        
        return result;
    }
};

int main() {
    string s = "()())()";
    
    Solution sol;
    vector<string> res = sol.removeInvalidParentheses(s);
    
    cout << "Valid Parentheses:\n";
    for (string str : res) {
        cout << str << endl;
    }
    // Output: (())() , ()()()
    
    return 0;
}































/*
 * Problem: 301. Remove Invalid Parentheses (LeetCode Hard) - **FAANG BFS/DFS**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে যার মধ্যে কিছু ফাস্ট ব্র্যাকেট এবং অক্ষর আছে। স্ট্রিংটি ইনভ্যালিড হতে পারে (ব্র্যাকেট ম্যাচ না করলে)।
 * আপনাকে সর্বনিম্ন সংখ্যক ব্র্যাকেট রিমুভ (remove) করে সবগুলো ভ্যালিড স্ট্রিং তৈরি করতে হবে।
 * 
 * Optimal Approach (BFS):
 * যেহেতু "সর্বনিম্ন সংখ্যক" (minimum number of removals) বলা হয়েছে, তাই এটি মূলত Shortest Path বা BFS এর সমস্যা।
 * ১. প্রথমে পুরো স্ট্রিংটিকে কিউতে (queue) নেব।
 * ২. কিউ থেকে একটি করে স্ট্রিং পপ করব এবং চেক করব সেটি ভ্যালিড কিনা (`isValid()`)।
 * ৩. যদি ভ্যালিড হয়, তবে সেটিকে `result` এ রাখব এবং `found = true` করে দেব। 
 *    (`found = true` হলে আমরা আর ছোট লেন্থের স্ট্রিং চেক করব না, কারণ সর্বনিম্ন রিমুভাল পেয়ে গেছি)।
 * ৪. যদি ভ্যালিড না হয় (এবং `found = false` থাকে), তবে ওই স্ট্রিংয়ের প্রতিটি অক্ষর (ব্র্যাকেট) একবার করে মুছে নতুন স্ট্রিং বানাব 
 *    এবং কিউতে পুশ করব। 
 * ৫. ডুপ্লিকেট চেকিং এড়াতে একটি `unordered_set` (visited) ব্যবহার করব।
 * 
 * Time Complexity: O(2^N) - সবচেয়ে খারাপ ক্ষেত্রে।
 * Space Complexity: O(2^N) - কিউ এবং সেটের জন্য।
 */