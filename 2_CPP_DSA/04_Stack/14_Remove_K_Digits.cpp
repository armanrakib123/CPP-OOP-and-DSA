#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string removeKdigits(string num, int k) {
        string st = ""; // String as Stack
        
        for (char digit : num) {
            // যদি স্ট্যাকের টপ বড় হয় এবং k > 0 থাকে, তবে টপ মুছব
            while (!st.empty() && k > 0 && st.back() > digit) {
                st.pop_back();
                k--;
            }
            // লিডিং জিরো (leading zero) বাদ দেওয়ার জন্য চেক
            if (!st.empty() || digit != '0') {
                st.push_back(digit);
            }
        }
        
        // যদি এখনো k > 0 থাকে, তারমানে সংখ্যাটি ইনক্রিজিং অর্ডারে ছিল, তাই শেষ থেকে মুছব
        while (!st.empty() && k > 0) {
            st.pop_back();
            k--;
        }
        
        // যদি স্ট্যাক ফাঁকা হয়ে যায়
        if (st.empty()) return "0";
        
        return st;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    cout << "Remove 3 from '1432219': " << sol.removeKdigits("1432219", 3) << endl; // Output: "1219"
    cout << "Remove 1 from '10200': " << sol.removeKdigits("10200", 1) << endl;     // Output: "200"
    return 0;
}
























/*
 * Problem: 402. Remove K Digits (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সংখ্যার স্ট্রিং 'num' এবং একটি সংখ্যা 'k' দেওয়া আছে। 
 * সংখ্যাটি থেকে ঠিক k টি ডিজিট মুছে ফেলে অবশিষ্ট সংখ্যাটিকে সম্ভাব্য সবচেয়ে ছোট (smallest) সংখ্যা বানাতে হবে।
 * 
 * Optimal Approach (Monotonic Increasing Stack):
 * একটি ছোট সংখ্যা পেতে হলে, বামদিকের ডিজিটগুলো যতটা সম্ভব ছোট হতে হবে।
 * যেমন: "1432219" থেকে 1টি মুছলে যদি আমরা 4 মুছি, তবে সংখ্যাটি হবে "132219", যা ছোট।
 * তাই আমরা বাম থেকে ডানে যাব। যদি দেখি স্ট্যাকের টপে থাকা ডিজিটটি বর্তমান ডিজিটের চেয়ে বড়, 
 * তবে আমরা টপ ডিজিটটি মুছে ফেলব (যতক্ষণ k > 0 থাকে)। এর ফলে বড় ডিজিট বাদ পড়ে ছোট ডিজিট সামনে আসবে।
 * 
 * এজ কেস:
 * ১. যদি স্ট্রিং শেষ হওয়ার পরও k > 0 থাকে (যেমন "1234"), তবে শেষের দিক থেকে ডিজিট মুছব।
 * ২. রেজাল্ট স্ট্রিংয়ের শুরুতে থাকা "0" গুলোকে মুছে ফেলতে হবে (leading zeros)।
 * ৩. যদি স্ট্রিং পুরো ফাঁকা হয়ে যায়, তবে "0" রিটার্ন করতে হবে।
 * 
 * Time Complexity: O(n) - প্রতিটি ডিজিট একবার পুশ এবং একবার পপ হতে পারে।
 * Space Complexity: O(n)
 */