#include <iostream>
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>

using namespace std;


class Solution {
public:
    string frequencySort(string s) {
        unordered_map<char, int> count;
        for (char c : s) {
            count[c]++;
        }
        
        // Max-Heap: {frequency, char}
        priority_queue<pair<int, char>> maxHeap;
        
        for (auto& entry : count) {
            maxHeap.push({entry.second, entry.first});
        }
        
        string result = "";
        
        while (!maxHeap.empty()) {
            int freq = maxHeap.top().first;
            char c = maxHeap.top().second;
            maxHeap.pop();
            
            // freq সংখ্যক বার c কে রেজাল্টে যোগ করা
            result.append(freq, c); 
        }
        
        return result;
    }
};

int main() {
    string s = "tree";
    
    Solution sol;
    cout << "Sorted String: " << sol.frequencySort(s) << endl; 
    // Output: "eert" or "eetr"
    
    return 0;
}




























/*
 * Problem: 451. Sort Characters By Frequency (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে। এর অক্ষরগুলোকে তাদের ফ্রিকোয়েন্সি (আসার সংখ্যা) অনুযায়ী বড় থেকে ছোট সর্ট করতে হবে।
 * 
 * Optimal Approach (Max-Heap):
 * ১. প্রথমে একটি HashMap দিয়ে প্রতিটি অক্ষরের ফ্রিকোয়েন্সি গুনব।
 * ২. একটি Max-Heap এ `{frequency, char}` পেয়ার পুশ করব।
 *    (Max-Heap হওয়ার কারণে বেশি ফ্রিকোয়েন্সির অক্ষরটি রুটে থাকবে)।
 * ৩. এরপর হিপ থেকে একে একে টপ (top) এলিমেন্ট বের করব 
 *    এবং তার ফ্রিকোয়েন্সি অনুযায়ী রেজাল্ট স্ট্রিংয়ে অক্ষরটি যোগ করব। 
 *    (যেমন: ফ্রিকোয়েন্সি 3 এবং অক্ষর 'a' হলে "aaa" যোগ হবে)।
 * 
 * Time Complexity: O(N log K) - যেখানে K হলো ইউনিক অক্ষরের সংখ্যা (সর্বোচ্চ 62 যদি শুধু আলফানিউমেরিক হয়)। তাই এটি O(N)।
 * Space Complexity: O(N)
 */