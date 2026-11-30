#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
public:
    string customSortString(string order, string s) {
        // ১. অক্ষরের র‍্যাঙ্ক ম্যাপ তৈরি
        unordered_map<char, int> rank;
        for (int i = 0; i < order.length(); i++) {
            rank[order[i]] = i;
        }
        
        // ২. কাস্টম সর্ট
        // ল্যাম্বডা ফাংশনে rank ক্যাপচার করা হয়েছে
        sort(s.begin(), s.end(), [&](char a, char b) {
            // যদি অক্ষরটি rank ম্যাপে না থাকে, তার ডিফল্ট র‍্যাঙ্ক 0 হবে
            // আমরা চাচ্ছি সেগুলো শেষে থাকুক, তাই আমরা চাইলে ডিফল্ট মান 26 ধরতে পারি।
            // কিন্তু find() ব্যবহার করা বেশি সেইফ।
            int rankA = rank.count(a) ? rank[a] : 26;
            int rankB = rank.count(b) ? rank[b] : 26;
            
            return rankA < rankB; // ছোট র‍্যাঙ্ক আগে
        });
        
        return s;
    }
};

int main() {
    string order = "cba";
    string s = "abcd";
    
    Solution sol;
    cout << "Custom Sorted String: " << sol.customSortString(order, s) << endl; 
    // Output: "cbad"
    
    return 0;
}



























/*
 * Problem: 791. Custom Sort String (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `order` এবং `s` দেওয়া আছে।
 * `order` এ অক্ষরগুলো একটি নির্দিষ্ট (custom) অর্ডারে সাজানো আছে।
 * আপনাকে `s` এর অক্ষরগুলোকে `order` এর সিকোয়েন্স অনুযায়ী সর্ট করতে হবে। 
 * যে অক্ষরগুলো `order` এ নেই, সেগুলো যেকোনো জায়গায় বসতে পারে (সাধারণত শেষে)।
 * 
 * Optimal Approach (Custom Comparator with Hash Map):
 * ১. প্রথমে `order` এর প্রতিটি অক্ষরের জন্য একটি ওজন (weight/rank) সেট করব। 
 *    যেমন: `order = "cba"` হলে `rank['c'] = 0`, `rank['b'] = 1`, `rank['a'] = 2`।
 * ২. এরপর আমরা `std::sort` ব্যবহার করে `s` কে সর্ট করব।
 * ৩. আমাদের কাস্টম কম্পারেটর ফাংশন চেক করবে: 
 *    "কার র‍্যাঙ্ক ছোট?" যার র‍্যাঙ্ক ছোট সে আগে বসবে।
 * 
 * Time Complexity: O(N log N) (যেখানে N হলো s এর দৈর্ঘ্য)
 * Space Complexity: O(1) (কারণ র‍্যাঙ্ক ম্যাপে সর্বোচ্চ 26 টি অক্ষর থাকবে)
 */