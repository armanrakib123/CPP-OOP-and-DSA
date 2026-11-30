#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;


class Solution {
public:
    vector<int> partitionLabels(string s) {
        vector<int> lastIndex(26, 0);
        
        // ১. প্রতিটি অক্ষরের শেষ ইনডেক্স সংরক্ষণ করা
        for (int i = 0; i < s.length(); i++) {
            lastIndex[s[i] - 'a'] = i;
        }
        
        vector<int> result;
        int start = 0; // বর্তমান পার্টিশনের শুরু
        int end = 0;   // বর্তমান পার্টিশনের শেষ
        
        for (int i = 0; i < s.length(); i++) {
            // বর্তমান অক্ষরের শেষ ইনডেক্স দিয়ে পার্টিশনের সীমানা বাড়ানো
            end = max(end, lastIndex[s[i] - 'a']);
            
            // যদি আমরা পার্টিশনের সীমানায় পৌঁছে যাই
            if (i == end) {
                result.push_back(end - start + 1); // সাইজ যোগ করা
                start = i + 1; // নতুন পার্টিশন শুরু
            }
        }
        
        return result;
    }
};

int main() {
    string s = "ababcbacadefegdehijhklij";
    
    Solution sol;
    vector<int> res = sol.partitionLabels(s);
    
    cout << "Partition Sizes:\n";
    for (int size : res) {
        cout << size << " ";
    }
    cout << endl;
    // Output: 9 7 8 
    // ("ababcbaca", "defegde", "hijhklij")
    
    return 0;
}





















/*
 * Problem: 763. Partition Labels (LeetCode Medium) - **FAANG Greedy Two Pointers**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে। একে এমনভাবে কয়েকটি পার্টিশনে (খন্ডে) ভাগ করতে হবে, 
 * যেন একটি অক্ষর শুধুমাত্র একটি পার্টিশনেই থাকে (অর্থাৎ 'a' যদি প্রথম খন্ডে থাকে, তবে অন্য কোনো খন্ডে 'a' থাকতে পারবে না)।
 * পার্টিশনগুলোর সাইজ বের করতে হবে।
 * 
 * Optimal Approach (Greedy - Last Occurrence):
 * ১. প্রথমে আমরা প্রতিটি অক্ষরের সর্বশেষ ইনডেক্স (Last Occurrence) কোথায় তা বের করে একটি ম্যাপে/অ্যারেতে রাখব।
 * ২. এরপর স্ট্রিংয়ের উপর দিয়ে লুপ চালাব।
 * ৩. একটি ভ্যারিয়েবল `end` রাখব। বর্তমান অক্ষরের `last index` দিয়ে `end` কে আপডেট করব (`end = max(end, last_index[char])`)।
 * ৪. অর্থাৎ, এই অক্ষরটিকে সম্পূর্ণভাবে একটি পার্টিশনে রাখতে হলে আমাদের অন্তত `end` পর্যন্ত যেতেই হবে।
 * ৫. লুপ চলতে চলতে যখন `i == end` হবে, তার মানে আমরা এমন একটি পয়েন্টে এসেছি যার ভেতরের কোনো অক্ষরই এই পয়েন্টের বাইরে নেই।
 * ৬. তখন এটি একটি সম্পূর্ণ পার্টিশন হবে। পার্টিশনের সাইজ বের করে `result` এ রাখব এবং নতুন পার্টিশনের জন্য `start = i + 1` সেট করব।
 * 
 * Time Complexity: O(N) - স্ট্রিংয়ের উপর ২ বার লুপ (একবার লাস্ট ইনডেক্স বের করতে, একবার পার্টিশন করতে)।
 * Space Complexity: O(1) - কারণ মাত্র ২৬টি ইংরেজি অক্ষর (Constant size array)।
 */