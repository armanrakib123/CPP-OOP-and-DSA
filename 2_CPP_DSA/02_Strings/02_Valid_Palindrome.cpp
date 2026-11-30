#include <iostream>
#include <string>
#include <cctype>

using namespace std;

class Solution {
public:
    bool isPalindrome(string s) {
        int left = 0;
        int right = s.length() - 1;
        
        while (left < right) {
            // যদি left আলফানিউমেরিক না হয়
            if (!isalnum(s[left])) {
                left++;
            } 
            // যদি right আলফানিউমেরিক না হয়
            else if (!isalnum(s[right])) {
                right--;
            } 
            // দুটোই আলফানিউমেরিক হলে তুলনা করি
            else {
                if (tolower(s[left]) != tolower(s[right])) {
                    return false;
                }
                left++;
                right--;
            }
        }
        
        return true;
    }
};

int main() {
    Solution sol;
    cout << "isPalindrome(\"A man, a plan, a canal: Panama\"): " << (sol.isPalindrome("A man, a plan, a canal: Panama") ? "True" : "False") << endl;
    return 0;
}





































/*
 * Problem: 125. Valid Palindrome (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি স্ট্রিং প্যালিনড্রোম কি না তা চেক করতে হবে। শুধু আলফানিউমেরিক (A-Z, a-z, 0-9) ক্যারেক্টারগুলো ধরতে হবে এবং কেস (case) ইগনোর করতে হবে।
 * 
 * Optimal Approach (Two Pointers):
 * আমরা স্ট্রিংয়ের শুরু (left) এবং শেষ (right) থেকে দুটি পয়েন্টার চালাব।
 * যদি কোনো পয়েন্টার আলফানিউমেরিক ক্যারেক্টার না পায়, তবে তাকে এগিয়ে নেব।
 * যখন দুটি পয়েন্টারই আলফানিউমেরিক ক্যারেক্টার পাবে, তখন তাদের লোয়ার কেস (lowercase) করে তুলনা করব। 
 * যদি না মিলে, তবে False. যদি লুপ শেষ হওয়া পর্যন্ত সব মিলে যায়, তবে True.
 * 
 * Time Complexity: O(n) - একবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - কোনো এক্সট্রা স্পেস নেই।
 */