#include <iostream>
#include <string>
#include <vector>

using namespace std;


class Solution {
public:
    char findTheDifference(string s, string t) {
        char result = 0;
        
        // s এর সবগুলো অক্ষরের XOR
        for (char c : s) {
            result ^= c;
        }
        
        // t এর সবগুলো অক্ষরের XOR
        for (char c : t) {
            result ^= c;
        }
        
        return result;
    }
    
    /*
    // Hashing Approach (Frequency Array)
    char findTheDifferenceHash(string s, string t) {
        vector<int> count(26, 0);
        for (char c : t) count[c - 'a']++;
        for (char c : s) count[c - 'a']--;
        for (int i = 0; i < 26; i++) {
            if (count[i] == 1) return i + 'a';
        }
        return ' ';
    }
    */
};

int main() {
    string s = "abcd";
    string t = "abcde";
    
    Solution sol;
    cout << "The added character is: '" << sol.findTheDifference(s, t) << "'" << endl; 
    // Output: 'e'
    
    return 0;
}


























/*
 * Problem: 389. Find the Difference (LeetCode Easy) - **FAANG Bitwise XOR / Hashing**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং `s` এবং `t` দেওয়া আছে। 
 * `t` স্ট্রিংটি `s` এর অক্ষরগুলোকে এলোমেলো (shuffle) করে তৈরি করা হয়েছে এবং 
 * এরপর `t` এর যেকোনো এক জায়গায় একটি অতিরিক্ত রেন্ডম অক্ষর যোগ করা হয়েছে। 
 * সেই অতিরিক্ত অক্ষরটি খুঁজে বের করতে হবে।
 * 
 * Optimal Approach 1 (Frequency Array - Hashing):
 * `t` এর অক্ষরগুলো 26 সাইজের অ্যারেতে কাউন্ট বাড়াব, এবং `s` এর অক্ষরগুলোর জন্য কাউন্ট কমাব।
 * শেষে যার কাউন্ট 1 থাকবে, সেটাই অতিরিক্ত অক্ষর। (Time: O(N), Space: O(1))
 * 
 * Optimal Approach 2 (Bitwise XOR):
 * আমরা জানি একই জিনিসের XOR করলে রেজাল্ট 0 হয় (`a ^ a = 0`)। 
 * যেহেতু `t` তে শুধু একটি অক্ষর বাদে বাকি সব অক্ষর `s` এর সাথেই মিলে যায় (ডুপ্লিকেট), 
 * তাই আমরা `s` এবং `t` এর সবগুলো অক্ষরের XOR করলে 
 * সব ডুপ্লিকেটগুলো কেটে 0 হয়ে যাবে এবং শুধু অতিরিক্ত অক্ষরটি বেঁচে থাকবে!
 * (Time: O(N), Space: O(1)) - এটি সবচেয়ে অপ্টিমাইজড এবং স্মার্ট উপায়।
 */