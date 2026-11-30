#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;


class Solution {
public:
    string reorganizeString(string s) {
        unordered_map<char, int> freqMap;
        for (char c : s) {
            freqMap[c]++;
        }
        
        // Max-Heap: {frequency, char}
        priority_queue<pair<int, char>> maxHeap;
        for (auto& entry : freqMap) {
            maxHeap.push({entry.second, entry.first});
        }
        
        string result = "";
        pair<int, char> prev = {-1, '#'}; // হোল্ড করার জন্য ভ্যারিয়েবল
        
        while (!maxHeap.empty()) {
            auto curr = maxHeap.top();
            maxHeap.pop();
            
            result += curr.second; // রেজাল্টে যোগ করা
            curr.first--; // ফ্রিকোয়েন্সি কমানো
            
            // আগের 홀্ড করা অক্ষরটিকে হিপে পুশ করা (যদি অবশিষ্ট থাকে)
            if (prev.first > 0) {
                maxHeap.push(prev);
            }
            
            // বর্তমানটিকে হোল্ড করা যাতে ঠিক পরেরবার আবার না বসে
            prev = curr;
        }
        
        // যদি সবগুলো অক্ষর বসানো সম্ভব না হয়
        if (result.length() != s.length()) {
            return "";
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    string s1 = "aab";
    cout << "Reorganized 'aab': " << sol.reorganizeString(s1) << endl; // Output: aba
    
    string s2 = "aaab";
    cout << "Reorganized 'aaab': " << sol.reorganizeString(s2) << endl; // Output: "" (সম্ভব নয়)
    
    return 0;
}























/*
 * Problem: 767. Reorganize String (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে। আমাদের এটিকে এমনভাবে রিয়ারঞ্জ (reorganize) করতে হবে যেন 
 * পাশাপাশি দুটি অক্ষর একই না হয়। যদি এমনটি করা সম্ভব না হয়, তবে একটি খালি স্ট্রিং রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Greedy with Max-Heap):
 * ১. প্রথমে প্রতিটি অক্ষরের ফ্রিকোয়েন্সি বের করব।
 * ২. একটি Max-Heap এ {ফ্রিকোয়েন্সি, অক্ষর} পুশ করব যাতে সবচেয়ে বেশিবার আসা অক্ষরটি সবার ওপরে থাকে।
 * ৩. প্রতিবার হিপ থেকে সবচেয়ে বেশি ফ্রিকোয়েন্সি থাকা অক্ষরটি নিয়ে রেজাল্ট স্ট্রিংয়ে বসাব।
 * ৪. সমস্যা হলো: একই অক্ষর দু'বার বসানো যাবে না। তাই যে অক্ষরটি বসালাম, সেটিকে একটি টেম্পোরারি (prev) ভ্যারিয়েবলে হোল্ড করব 
 *    যাতে সে ঠিক পরের লুপেই আবার হিপ থেকে বেরিয়ে না আসে।
 * ৫. পরবর্তী লুপে যখন অন্য কোনো অক্ষর বসাব, তখন আগের 홀্ড করা (prev) অক্ষরটির ফ্রিকোয়েন্সি > 0 থাকলে তাকে আবার হিপে পুশ করব।
 * ৬. শেষে যদি স্ট্রিংয়ের সাইজ আসল স্ট্রিংয়ের সমান হয়, তবে রেজাল্ট প্রিন্ট করব, নয়তো ""।
 * 
 * Time Complexity: O(N log K) - যেখানে K হলো ইউনিক অক্ষরের সংখ্যা (সর্বোচ্চ ২৬)। তাই মূলত O(N)।
 * Space Complexity: O(K) - হিপ এবং ম্যাপের জন্য।
 */