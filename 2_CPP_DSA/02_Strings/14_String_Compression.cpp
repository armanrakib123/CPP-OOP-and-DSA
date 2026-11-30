#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    int compress(vector<char>& chars) {
        int write = 0;
        int read = 0;
        
        while (read < chars.size()) {
            char currentChar = chars[read];
            int count = 0;
            
            // একই ক্যারেক্টার কতবার আছে তা গুণছি
            while (read < chars.size() && chars[read] == currentChar) {
                read++;
                count++;
            }
            
            // ক্যারেক্টারটি লিখছি
            chars[write++] = currentChar;
            
            // যদি count 1 এর বেশি হয়, তবে সংখ্যাটিকে ক্যারেক্টার হিসেবে লিখছি
            if (count > 1) {
                string countStr = to_string(count);
                for (char c : countStr) {
                    chars[write++] = c;
                }
            }
        }
        
        return write; // নতুন দৈর্ঘ্য
    }
};

int main() {
    Solution sol;
    vector<char> chars = {'a','a','b','b','c','c','c'};
    int newLen = sol.compress(chars);
    
    cout << "Compressed: ";
    for (int i = 0; i < newLen; i++) cout << chars[i];
    cout << endl; // Output: a2b2c3
    
    return 0;
}



































/*
 * Problem: 443. String Compression (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি character array দেওয়া আছে। যদি পাশাপাশি একাধিক একই ক্যারেক্টার থাকে, তবে তাদের কম্প্রেস (compress) করে ক্যারেক্টার ও সংখ্যা লিখতে হবে (যেমন: a,a,b,b,c,c,c -> a,2,b,2,c,3)।
 * শর্ত হলো O(1) স্পেসে in-place করতে হবে এবং নতুন সাইজ রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Two Pointers):
 * আমরা দুটি পয়েন্টার রাখব: 
 * 'write' পয়েন্টার যেখানে কম্প্রেসড ডেটা লিখব।
 * 'read' পয়েন্টার দিয়ে মূল অ্যারে ট্রাভার্স করব।
 * যখন 'read' এ একই ক্যারেক্টার পাব, আমরা count বাড়াব। যখন নতুন ক্যারেক্টার পাব, তখন 'write' ইনডেক্সে ক্যারেক্টারটি লিখব এবং count > 1 হলে count এর সংখ্যাগুলোও লিখব।
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স।
 * Space Complexity: O(1) - ইন-প্লেস।
 */