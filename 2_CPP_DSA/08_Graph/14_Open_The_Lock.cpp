#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <queue>

using namespace std;


class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        unordered_set<string> deadSet(deadends.begin(), deadends.end());
        
        if (deadSet.count("0000")) return -1;
        
        queue<pair<string, int>> q; // {current_combination, steps}
        q.push({"0000", 0});
        deadSet.insert("0000"); // Visited mark
        
        while (!q.empty()) {
            string curr = q.front().first;
            int steps = q.front().second;
            q.pop();
            
            if (curr == target) return steps;
            
            // ৪টি ডিজিটের জন্য ২ দিকে (উপরে ও নিচে) মোট ৮টি নতুন অবস্থা তৈরি
            for (int i = 0; i < 4; i++) {
                char ch = curr[i];
                
                // ১ ধাপ সামনে (Forward: 9 -> 0)
                string up = curr;
                up[i] = (ch == '9') ? '0' : ch + 1;
                if (!deadSet.count(up)) {
                    q.push({up, steps + 1});
                    deadSet.insert(up);
                }
                
                // ১ ধাপ পেছনে (Backward: 0 -> 9)
                string down = curr;
                down[i] = (ch == '0') ? '9' : ch - 1;
                if (!deadSet.count(down)) {
                    q.push({down, steps + 1});
                    deadSet.insert(down);
                }
            }
        }
        
        return -1;
    }
};

int main() {
    vector<string> deadends = {"0201", "0101", "0102", "1212", "2002"};
    string target = "0202";
    
    Solution sol;
    cout << "Min Steps to Open Lock: " << sol.openLock(deadends, target) << endl; 
    // Output: 6
    
    return 0;
}
























/*
 * Problem: 752. Open the Lock (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের কাছে একটি ৪-ডিজিটের তালা (0000 থেকে 9999) আছে। 
 * প্রতিবার আমরা যেকোনো একটি চাকা (digit) ১ ধাপ সামনে (যেমন 0->1, 9->0) বা ১ ধাপ পেছনে (যেমন 0->9, 1->0) ঘুরাতে পারি।
 * কিছু "deadends" দেওয়া আছে যেখানে পৌঁছালে তালা আর কাজ করবে না। 
 * আমাদের "0000" থেকে `target` এ পৌঁছানোর শর্টেস্ট পাথ (ন্যূনতম স্টেপস) বের করতে হবে।
 * 
 * Optimal Approach (BFS):
 * এটি হুবহু Word Ladder এর মতো। 
 * ১. প্রথমে `deadends` গুলোকে একটি Hash Set এ রাখব। যদি "0000" নিজেই deadend হয়, তবে 0 রিটার্ন করব।
 * ২. Queue তে "0000" পুশ করব এবং সেট থেকে রিমুভ (visited mark) করে দেব।
 * ৩. BFS চালানোর সময়, প্রতিটি লেভেলে আমরা বর্তমান স্ট্রিংয়ের ৪টি ডিজিটের প্রতিটিকে ১ করে বাড়াব এবং ১ করে কমাব (মোট ৮টি অপশন)।
 * ৪. যদি নতুন অবস্থা সেটে না থাকে, তবে তাকে Queue তে অ্যাড করব।
 * ৫. যখনই `target` এ পৌঁছাব, স্টেপ সংখ্যা রিটার্ন করব।
 * 
 * Time Complexity: O(10^4) = O(10000) - কারণ সর্বোচ্চ ১০০০০ টি পসিবল কম্বিনেশন আছে।
 * Space Complexity: O(10^4) - Queue এবং Set এর জন্য।
 */