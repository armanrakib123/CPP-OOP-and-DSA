#include <iostream>
#include <unordered_set>

using namespace std;


class Solution {
private:
    // ডিজিটগুলোর বর্গের যোগফল বের করার ফাংশন
    int getNext(int n) {
        int totalSum = 0;
        while (n > 0) {
            int digit = n % 10;
            totalSum += digit * digit;
            n /= 10;
        }
        return totalSum;
    }

public:
    bool isHappy(int n) {
        unordered_set<int> seen;
        
        while (n != 1 && seen.find(n) == seen.end()) {
            seen.insert(n);
            n = getNext(n); // পরবর্তী সংখ্যা জেনারেট
        }
        
        return n == 1; // লুপ ভাঙার পর n যদি 1 হয় তবে Happy, নইলে সাইকেল ছিল (False)
    }
};

int main() {
    int n = 19;
    int m = 2;
    
    Solution sol;
    cout << n << " is Happy? " << (sol.isHappy(n) ? "Yes" : "No") << endl; // Output: Yes
    cout << m << " is Happy? " << (sol.isHappy(m) ? "Yes" : "No") << endl; // Output: No
    
    return 0;
}



























/*
 * Problem: 202. Happy Number (LeetCode Easy) - **FAANG Cycle Detection**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ধনাত্মক সংখ্যা `n` দেওয়া আছে। 
 * সংখ্যাটিকে তার ডিজিটগুলোর বর্গের যোগফল (sum of the squares of its digits) দিয়ে রিপ্লেস করতে হবে। 
 * এই প্রসেস রিপিট করতে হবে যতক্ষণ না:
 * ১. যোগফল 1 হয় (তাহলে এটি Happy Number, Return true)।
 * ২. অথবা একটি সাইকেল (cycle/লুপ) তৈরি হয় যা কখনো 1 এ পৌঁছায় না (Return false)।
 * 
 * Optimal Approach (Hash Set to Detect Cycle):
 * আমরা প্রতিটি যোগফল বের করব এবং একটি Hash Set `seen` এ রাখব।
 * যদি কোনো যোগফল আগে থেকেই সেটে থাকে, তার মানে আমরা একটি সাইকেলে আটকা পড়েছি! 
 * (কারণ এরপর আবার একই সংখ্যাগুলোই ঘুরেফিরে আসবে)। তখন সাথে সাথে `false` রিটার্ন করব।
 * 
 * (বিকল্পভাবে Floyd's Cycle Detection / Fast and Slow Pointers ও ব্যবহার করা যায়, যা স্পেস O(1) নেয়)।
 * 
 * Time Complexity: O(log N) - ডিজিটের বর্গের যোগফল খুব দ্রুত ছোট হয়ে আসে।
 * Space Complexity: O(log N) - সেটের জন্য।
 */