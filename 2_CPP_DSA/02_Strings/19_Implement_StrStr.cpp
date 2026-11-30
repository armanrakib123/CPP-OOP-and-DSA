#include <iostream>
#include <string>

using namespace std;


class Solution {
public:
    int strStr(string haystack, string needle) {
        if (needle.empty()) return 0;
        
        int n = haystack.length();
        int m = needle.length();
        
        if (n < m) return -1;
        
        for (int i = 0; i <= n - m; i++) {
            // যদি প্রথম ক্যারেক্টার মিলে, তবে সাব-স্ট্রিং চেক করব (অপ্টিমাইজেশন)
            if (haystack[i] == needle[0]) {
                if (haystack.substr(i, m) == needle) {
                    return i;
                }
            }
        }
        
        return -1;
    }
};

int main() {
    Solution sol;
    cout << "Index of 'sad' in 'sadbutsad': " << sol.strStr("sadbutsad", "sad") << endl; // Output: 0
    return 0;
}



























/*
 * Problem: 28. Find the Index of the First Occurrence in a String (LeetCode Easy)
 * 
 * Approach & Intuition:
 * haystack স্ট্রিংয়ের মধ্যে needle স্ট্রিংটি কোথায় আছে তার শুরুর ইনডেক্স বের করতে হবে (এটি C++ এর find() বা C এর strstr() এর মতো)।
 * 
 * Optimal Approach (Sliding Window / Substring Comparison):
 * আমরা haystack এর উপর লুপ চালাব এবং needle এর সাইজের সাব-স্ট্রিং কেটে চেক করব।
 * KMP অ্যালগরিদম O(n+m) সময়ে করতে পারে, কিন্তু বিল্ট-ইন ফাংশন বা সাধারণ সাব-স্ট্রিং তুলনাই এই প্রবলেমের জন্য যথেষ্ট।
 * 
 * Time Complexity: O(N * M) - সাধারণ চেক।
 * Space Complexity: O(1)
 */