#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    string removeDuplicates(string s) {
        string result = ""; // এটি আমাদের Stack হিসেবে কাজ করবে
        
        for (char c : s) {
            // যদি রেজাল্ট স্ট্রিং খালি না হয় এবং শেষ ক্যারেক্টার বর্তমান ক্যারেক্টারের সমান হয়
            if (!result.empty() && result.back() == c) {
                result.pop_back(); // ডুপ্লিকেট ক্যারেক্টার মুছে ফেলছি
            } else {
                result.push_back(c); // নতুন ক্যারেক্টার যোগ করছি
            }
        }
        
        return result;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    
    string test1 = "abbaca";
    cout << "Original: " << test1 << "\nRemoved: " << sol.removeDuplicates(test1) << endl; 
    // Explanation:
    // abbaca -> b আর b পাশাপাশি, মুছে ফেলি -> aaca
    // aaca -> a আর a পাশাপাশি, মুছে ফেলি -> ca
    // Output: "ca"
    
    return 0;
}
























/*
 * Problem: 1047. Remove All Adjacent Duplicates In String (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং থেকে পাশাপাশি থাকা একই ক্যারেক্টার (যেমন "aa" বা "bb") মুছে ফেলতে হবে।
 * একবার মুছে ফেলার পর নতুন ক্যারেক্টারগুলো পাশাপাশি আসতে পারে, তাদেরও মুছতে হবে।
 * 
 * Optimal Approach (Using String as Stack):
 * C++ এ string ডেটা স্ট্রাকচারটি নিজেই একটি Stack এর মতো আচরণ করতে পারে (push_back, pop_back এর সাহায্যে)।
 * আমরা মূল স্ট্রিংয়ের উপর দিয়ে ট্রাভার্স করব।
 * যদি আমাদের রেজাল্ট স্ট্রিংয়ের (স্ট্যাকের) সর্বশেষ ক্যারেক্টার বর্তমান ক্যারেক্টারের সমান হয়, তবে আমরা পপ (pop_back) করব।
 * অন্যথায় বর্তমান ক্যারেক্টারটি পুশ (push_back) করব।
 * 
 * Time Complexity: O(n) - যেখানে n হলো স্ট্রিংয়ের দৈর্ঘ্য।
 * Space Complexity: O(n) - ওস্ট কেসে রেজাল্ট স্ট্রিংয়ে সবগুলো ক্যারেক্টার থাকতে পারে।
 */