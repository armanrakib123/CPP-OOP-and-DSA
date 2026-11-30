#include <iostream>
#include <string>
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    string reorganizeString(string s) {
        vector<int> count(26, 0);
        for (char c : s) count[c - 'a']++;
        
        // Max Heap: {frequency, character}
        priority_queue<pair<int, char>> pq;
        for (int i = 0; i < 26; i++) {
            if (count[i] > 0) {
                // যদি কোনো ক্যারেক্টার (N+1)/2 এর চেয়ে বেশি থাকে, তবে সমাধান সম্ভব নয়
                if (count[i] > (s.length() + 1) / 2) return "";
                pq.push({count[i], i + 'a'});
            }
        }
        
        string result = "";
        pair<int, char> prev = {0, '#'}; // আগের ক্যারেক্টার (শুরুতে ডামি ভ্যালু)
        
        while (!pq.empty()) {
            auto current = pq.top();
            pq.pop();
            
            result += current.second;
            current.first--;
            
            // আগের ক্যারেক্টারটি যদি বাকি থাকে, তবে সেটিকে আবার Heap এ দিই
            if (prev.first > 0) {
                pq.push(prev);
            }
            
            // বর্তমান ক্যারেক্টারটি এখন "আগের" ক্যারেক্টার হয়ে গেল
            prev = current;
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    cout << "Reorganize 'aab': " << sol.reorganizeString("aab") << endl; // Output: "aba"
    return 0;
}

























/*
 * Problem: 767. Reorganize String (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিং দেওয়া আছে। এর ক্যারেক্টারগুলোকে এমনভাবে সাজাতে হবে যেন পাশাপাশি দুটি ক্যারেক্টার এক না হয়।
 * যদি এমনভাবে সাজানো সম্ভব না হয়, তবে ফাঁকা স্ট্রিং "" রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Max-Heap / Greedy):
 * আমরা একটি Max-Heap (Priority Queue) ব্যবহার করব যেখানে ক্যারেক্টারগুলো তাদের ফ্রিকোয়েন্সি অনুযায়ী থাকবে (সবচেয়ে বেশি ফ্রিকোয়েন্সির ক্যারেক্টার প্রথমে)।
 * আমরা প্রতিবার Heap থেকে সবচেয়ে বেশি ফ্রিকোয়েন্সি থাকা ক্যারেক্টারটি বের করে রেজাল্টে যোগ করব 
 * এবং ঠিক আগের বার যে ক্যারেক্টারটি যোগ করেছিলাম, তার ফ্রিকোয়েন্সি যদি 0 এর বেশি থাকে, তবে সেটিকে আবার Heap এ ঢোকাব।
 * 
 * Time Complexity: O(N log A) - যেখানে N হলো স্ট্রিং সাইজ এবং A হলো অ্যালফাবেটের সাইজ (26)। 
 * Space Complexity: O(A)
 */