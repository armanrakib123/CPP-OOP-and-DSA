#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    void reverseString(vector<char>& s) {
        int left = 0;
        int right = s.size() - 1;
        
        while (left < right) {
            swap(s[left], s[right]); // অদলবদল করছি
            left++;
            right--;
        }
    }
};

int main() {
    Solution sol;
    vector<char> s = {'h', 'e', 'l', 'l', 'o'};
    sol.reverseString(s);
    
    cout << "Reversed: ";
    for (char c : s) cout << c;
    cout << endl; // Output: olleh
    
    return 0;
}

































/*
 * Problem: 344. Reverse String (LeetCode Easy)
 * 
 * Approach & Intuition:
 * একটি character array দেওয়া আছে, সেটিকে in-place রিভার্স (উল্টো) করতে হবে।
 * 
 * Optimal Approach (Two Pointers):
 * আমরা দুটি পয়েন্টার নেব: একটি শুরুতে (left = 0) এবং একটি শেষে (right = n-1)।
 * আমরা left এবং right এর ভ্যালু অদলবদল (swap) করব এবং left কে সামনে, right কে পেছনে সরাব।
 * যতক্ষণ left < right থাকে ততক্ষণ এটি চলবে।
 * 
 * Time Complexity: O(n) - যেখানে n হলো অ্যারের সাইজ।
 * Space Complexity: O(1) - কোনো অতিরিক্ত স্পেস ব্যবহার করিনি।
 */