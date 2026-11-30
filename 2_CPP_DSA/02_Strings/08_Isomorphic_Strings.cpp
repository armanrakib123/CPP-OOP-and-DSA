#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isIsomorphic(string s, string t) {
        if (s.length() != t.length()) return false;
        
        vector<int> mapS(256, 0);
        vector<int> mapT(256, 0);
        
        for (int i = 0; i < s.length(); i++) {
            // যদি আগের ম্যাপিং ইনডেক্স না মেলে
            if (mapS[s[i]] != mapT[t[i]]) {
                return false;
            }
            
            // বর্তমান ইনডেক্স + 1 সেভ করছি (0 মানে এখনো ম্যাপ হয়নি বোঝাতে)
            mapS[s[i]] = i + 1;
            mapT[t[i]] = i + 1;
        }
        
        return true;
    }
};

int main() {
    Solution sol;
    cout << "Isomorphic ('egg', 'add'): " << (sol.isIsomorphic("egg", "add") ? "True" : "False") << endl; // Output: True
    return 0;
}




























/*
 * Problem: 205. Isomorphic Strings (LeetCode Easy)
 * 
 * Approach & Intuition:
 * দুটি স্ট্রিং s এবং t Isomorphic হবে যদি s এর প্রতিটি ক্যারেক্টারকে t এর একটি নির্দিষ্ট ক্যারেক্টার দিয়ে প্রতিস্থাপন (map) করা যায়।
 * কোনো দুটি ভিন্ন ক্যারেক্টার একই ক্যারেক্টারে ম্যাপ করতে পারবে না।
 * 
 * Optimal Approach (Two Arrays for Mapping):
 * আমরা দুটি 256-সাইজের (ASCII) অ্যারে নেব। 
 * আমরা দেখব s[i] ক্যারেক্টারটি সর্বশেষ t এর কোন ক্যারেক্টারের সাথে ম্যাপ হয়েছিল এবং উল্টোটাও চেক করব।
 * সবচেয়ে সহজ উপায় হলো: আমরা স্ট্রিং ট্রাভার্স করার সময় প্রতিটি ক্যারেক্টারের সর্বশেষ দেখা ইনডেক্স সংরক্ষণ করব। 
 * যদি s[i] এবং t[i] এর সর্বশেষ ইনডেক্স আলাদা হয়, তবে তারা Isomorphic নয়।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স।
 * Space Complexity: O(1) - 256 সাইজের অ্যারে কনস্ট্যান্ট স্পেস।
 */