#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    string addStrings(string num1, string num2) {
        int i = num1.length() - 1;
        int j = num2.length() - 1;
        int carry = 0;
        string result = "";
        
        while (i >= 0 || j >= 0 || carry > 0) {
            int digit1 = (i >= 0) ? num1[i] - '0' : 0;
            int digit2 = (j >= 0) ? num2[j] - '0' : 0;
            
            int sum = digit1 + digit2 + carry;
            result += to_string(sum % 10);
            carry = sum / 10;
            
            i--;
            j--;
        }
        
        // যেহেতু আমরা পিছন থেকে যোগ করে সামনে লিখেছি, তাই রেজাল্টটি উল্টে দিতে হবে
        reverse(result.begin(), result.end());
        return result;
    }
};

int main() {
    Solution sol;
    cout << "Add '11' and '123': " << sol.addStrings("11", "123") << endl; // Output: "134"
    return 0;
}





























/*
 * Problem: 415. Add Strings (LeetCode Easy)
 * 
 * Approach & Intuition:
 * দুটি পজিটিভ ইন্টিজার স্ট্রিং হিসেবে দেওয়া আছে, তাদের যোগফল স্ট্রিং হিসেবেই রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Two Pointers / School Addition):
 * আমরা দুটি স্ট্রিংয়েরই শেষ থেকে (এককের ঘর থেকে) ট্রাভার্স শুরু করব।
 * প্রতিটি ডিজিটকে ইন্টিজারে রূপান্তর করে যোগ করব এবং আগের ক্যারি (carry) থাকলে সেটাও যোগ করব।
 * যোগফলের শেষের ডিজিট রেজাল্ট স্ট্রিংয়ে বসাব এবং বাকি অংশ (যোগফল / 10) ক্যারি হিসেবে রাখব।
 * 
 * Time Complexity: O(max(M, N)) - যেখানে M এবং N হলো দুটি স্ট্রিংয়ের দৈর্ঘ্য।
 * Space Complexity: O(max(M, N)) - রেজাল্ট স্ট্রিং।
 */