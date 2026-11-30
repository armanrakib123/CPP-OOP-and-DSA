#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>

using namespace std;


class Solution {
public:
    string reorganizeString(string s) {
        unordered_map<char, int> count;
        for (char c : s) {
            count[c]++;
            // যদি কোনো একটি অক্ষর অর্ধেকের বেশি থাকে, তবে ইম্পসিবল
            if (count[c] > (s.length() + 1) / 2) return "";
        }
        
        // Max heap: {frequency, character}
        priority_queue<pair<int, char>> pq;
        for (auto& pair : count) {
            pq.push({pair.second, pair.first});
        }
        
        string result = "";
        
        // ২টা করে অক্ষর বের করে পাশাপাশি বসানো
        while (pq.size() >= 2) {
            auto first = pq.top(); pq.pop();
            auto second = pq.top(); pq.pop();
            
            result += first.second;
            result += second.second;
            
            if (--first.first > 0) pq.push(first);
            if (--second.first > 0) pq.push(second);
        }
        
        // যদি ১টি অক্ষর বাকি থাকে
        if (!pq.empty()) {
            result += pq.top().second;
        }
        
        return result;
    }
};

int main() {
    string s = "aab";
    
    Solution sol;
    cout << "Reorganized String: " << sol.reorganizeString(s) << endl; 
    // Output: "aba"
    
    string s2 = "aaab";
    cout << "Reorganized String 2: " << sol.reorganizeString(s2) << endl; 
    // Output: ""
    
    return 0;
}






















/*
 * Problem: 767. Reorganize String (LeetCode Medium) - **FAANG Priority Queue / Greedy**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে। একে এমনভাবে রিঅ্যারেঞ্জ করতে হবে যেন কোনো দুটি একই অক্ষর পাশাপাশি না থাকে।
 * যদি করা সম্ভব না হয়, তবে এম্পটি স্ট্রিং ("") রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Greedy with Max Heap):
 * ১. প্রথমে প্রতিটি অক্ষরের ফ্রিকোয়েন্সি (count) কাউন্ট করব।
 * ২. যদি কোনো অক্ষরের ফ্রিকোয়েন্সি `(N + 1) / 2` এর চেয়ে বেশি হয়, তবে তাকে রিঅ্যারেঞ্জ করা অসম্ভব (Return "")।
 * ৩. একটি Max Heap (Priority Queue) নেব যা অক্ষরগুলোকে ফ্রিকোয়েন্সি অনুযায়ী বড় থেকে ছোট সাজাবে।
 * ৪. আমরা সবসময় সবচেয়ে বেশি ফ্রিকোয়েন্সি থাকা অক্ষরটিকে আগে বসাব (Greedy choice), কারণ তাকে বসানোর জায়গা বেশি লাগবে।
 * ৫. একসাথে ২টা করে আলাদা আলাদা অক্ষর হিপ থেকে বের করে স্ট্রিংয়ে যোগ করব, তাদের ফ্রিকোয়েন্সি কমাব, 
 *    এবং যদি ফ্রিকোয়েন্সি > 0 থাকে তবে আবার হিপে পুশ করব।
 * ৬. শেষে যদি হিপে ১টি অক্ষর থাকে, তবে সেটি যোগ করে দেব।
 * 
 * Time Complexity: O(N log K) - যেখানে K হলো ইউনিক অক্ষরের সংখ্যা (সর্বোচ্চ 26)। তাই এটি মূলত O(N)।
 * Space Complexity: O(K) = O(1)
 */