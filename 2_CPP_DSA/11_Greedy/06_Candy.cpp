#include <iostream>
#include <vector>
#include <numeric>

using namespace std;


class Solution {
public:
    int candy(vector<int>& ratings) {
        int n = ratings.size();
        if (n == 0) return 0;
        
        vector<int> candies(n, 1); // শর্ত ১: সবাইকে কমপক্ষে ১টি ক্যান্ডি
        
        // Left to Right (বামের সাথে তুলনা)
        for (int i = 1; i < n; i++) {
            if (ratings[i] > ratings[i - 1]) {
                candies[i] = candies[i - 1] + 1;
            }
        }
        
        // Right to Left (ডানের সাথে তুলনা)
        for (int i = n - 2; i >= 0; i--) {
            if (ratings[i] > ratings[i + 1]) {
                // আগে থেকেই যদি বেশি পেয়ে থাকে তবে আর বাড়ানোর দরকার নেই
                candies[i] = max(candies[i], candies[i + 1] + 1);
            }
        }
        
        // মোট ক্যান্ডি কাউন্ট
        int total = 0;
        for (int c : candies) {
            total += c;
        }
        
        return total;
    }
};

int main() {
    vector<int> ratings = {1, 0, 2};
    
    Solution sol;
    cout << "Minimum Candies: " << sol.candy(ratings) << endl; 
    // Output: 5 (2 + 1 + 2)
    
    return 0;
}



















/*
 * Problem: 135. Candy (LeetCode Hard) - **FAANG Two-Pass Greedy**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু বাচ্চা লাইনে দাঁড়িয়ে আছে, প্রত্যেকের একটি রেটিং (rating) দেওয়া আছে। 
 * শর্ত:
 * ১. প্রত্যেক বাচ্চাকে কমপক্ষে ১টি ক্যান্ডি দিতে হবে।
 * ২. যদি কোনো বাচ্চার রেটিং তার পাশের বাচ্চার চেয়ে বেশি হয়, তবে তাকে অবশ্যই তার পাশের বাচ্চার চেয়ে বেশি ক্যান্ডি দিতে হবে।
 * সর্বনিম্ন মোট কতগুলো ক্যান্ডি লাগবে?
 * 
 * Optimal Approach (Two Pass Greedy):
 * একসাথে দুই পাশের কন্ডিশন চেক করা কঠিন। তাই আমরা সমস্যাটিকে দুই ভাগে ভাগ করব।
 * ১. প্রথমে সবাইকে ১টি করে ক্যান্ডি দেব (`candies` অ্যারে 1 দিয়ে ইনিশিয়ালাইজ করা)।
 * ২. Left to Right Pass: বাম থেকে ডানে চেক করব। 
 *    যদি বর্তমান বাচ্চার রেটিং তার বামের বাচ্চার চেয়ে বেশি হয়, তবে তাকে বামের বাচ্চার চেয়ে ১টি ক্যান্ডি বেশি দেব।
 * ৩. Right to Left Pass: ডান থেকে বামে চেক করব। 
 *    যদি বর্তমান বাচ্চার রেটিং তার ডানের বাচ্চার চেয়ে বেশি হয় এবং তার ক্যান্ডি ডানের বাচ্চার চেয়ে কম বা সমান থাকে, 
 *    তবে তাকে ডানের বাচ্চার চেয়ে ১টি ক্যান্ডি বেশি দেব। 
 *    (এখানে `max(current, right + 1)` ব্যবহার করতে হবে, কারণ Left Pass এ সে হয়তো এমনিতেই বেশি পেয়েছিল)।
 * 
 * Time Complexity: O(N) - দুটি আলাদা লিনিয়ার পাস।
 * Space Complexity: O(N) - ক্যান্ডি অ্যারের জন্য।
 */