#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        // ১. দুটেকেই ছোট থেকে বড় সর্ট করা
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());
        
        int child = 0;
        int cookie = 0;
        
        while (child < g.size() && cookie < s.size()) {
            // যদি কুকি বাচ্চার চাহিদার সমান বা বড় হয়
            if (s[cookie] >= g[child]) {
                child++; // বাচ্চাকে খুশি করা হলো, পরের বাচ্চার কাছে যাও
            }
            // যেভাবেই হোক, বর্তমান কুকিটি চেক করা শেষ (হয় বাচ্চাকে দেওয়া হয়েছে, না হয় ফেলে দেওয়া হয়েছে)
            cookie++;
        }
        
        return child; // কতজন বাচ্চাকে খুশি করা গেছে
    }
};

int main() {
    vector<int> g = {1, 2, 3}; // বাচ্চাদের চাহিদা
    vector<int> s = {1, 1};    // কুকিজের সাইজ
    
    Solution sol;
    cout << "Max Content Children: " << sol.findContentChildren(g, s) << endl; 
    // Output: 1 (শুধু 1 চাহিদার বাচ্চাকে 1 সাইজের কুকি দিয়ে খুশি করা যাবে)
    
    return 0;
}






















/*
 * Problem: 455. Assign Cookies (LeetCode Easy) - **FAANG Greedy Base**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে কিছু বাচ্চা (g) এবং কিছু কুকিজ (s) আছে। প্রতিটি বাচ্চার একটি greed factor (`g[i]`) আছে 
 * যা নির্দেশ করে তাকে কত সাইজের কুকি দিলে সে খুশি হবে। 
 * প্রতিটি কুকির সাইজ (`s[j]`) দেওয়া আছে। সর্বোচ্চ কতজন বাচ্চাকে খুশি করা সম্ভব?
 * শর্ত: `s[j] >= g[i]` হতে হবে।
 * 
 * Optimal Approach (Greedy + Two Pointers):
 * ১. প্রথমে `g` (বাচ্চাদের চাহিদা) এবং `s` (কুকিজের সাইজ) উভয়কেই সর্ট করে নেব।
 * ২. আমরা সবচেয়ে কম চাহিদা সম্পন্ন বাচ্চাকে সবচেয়ে ছোট কুকি দিয়ে খুশি করার চেষ্টা করব (Greedy choice)।
 * ৩. দুটি পয়েন্টার নেব: `child` এবং `cookie`।
 * ৪. যদি বর্তমান `cookie` এর সাইজ বাচ্চার চাহিদার সমান বা বড় হয়, তবে বাচ্চাকে সেটি দেব (`child++`, `cookie++`)।
 * ৫. যদি কুকি ছোট হয়, তবে সেই কুকি দিয়ে এই বাচ্চাকে খুশি করা সম্ভব নয়, তাই পরের বড় কুকির দিকে যাব (`cookie++`)।
 * 
 * Time Complexity: O(N log N + M log M) - সর্টিং এর জন্য (যেখানে N বাচ্চার সংখ্যা, M কুকির সংখ্যা)।
 * Space Complexity: O(1)
 */