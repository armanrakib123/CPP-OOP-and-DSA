#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    bool lemonadeChange(vector<int>& bills) {
        int five = 0;
        int ten = 0;
        
        for (int bill : bills) {
            if (bill == 5) {
                five++;
            } 
            else if (bill == 10) {
                if (five == 0) return false;
                five--;
                ten++;
            } 
            else if (bill == 20) {
                // Greedy: আগে ১০ ডলারের নোট দিয়ে ভাঙতি দেওয়ার চেষ্টা
                if (ten > 0 && five > 0) {
                    ten--;
                    five--;
                } 
                // না থাকলে ৩টি ৫ ডলার
                else if (five >= 3) {
                    five -= 3;
                } 
                else {
                    return false;
                }
            }
        }
        
        return true;
    }
};

int main() {
    vector<int> bills = {5, 5, 5, 10, 20};
    
    Solution sol;
    cout << "Can provide change? " << (sol.lemonadeChange(bills) ? "Yes" : "No") << endl; 
    // Output: Yes
    
    return 0;
}





















/*
 * Problem: 860. Lemonade Change (LeetCode Easy) - **FAANG Simulation**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি লেমোনেডের দাম ৫ ডলার। কিছু কাস্টমার লাইনে দাঁড়িয়ে আছে যারা ৫, ১০ বা ২০ ডলারের নোট দেবে।
 * আপনার কাছে শুরুতে কোনো ভাঙতি নেই। আপনি কি প্রত্যেক কাস্টমারকে সঠিক ভাঙতি (change) দিতে পারবেন?
 * 
 * Optimal Approach (Greedy):
 * ১. আমরা ৫ এবং ১০ ডলারের নোটের কাউন্ট রাখব (২০ ডলারের নোট কাউন্ট করার দরকার নেই, কারণ এটি কাউকে ভাঙতি হিসেবে দেওয়া যাবে না)।
 * ২. কাস্টমার ৫ দিলে: `five++`।
 * ৩. কাস্টমার ১০ দিলে: ১টি ৫ ডলার ফেরত দিতে হবে। `five--`, `ten++`।
 * ৪. কাস্টমার ২০ দিলে: (Greedy Choice)
 *    - আমাদের ১৫ ডলার ভাঙতি দিতে হবে।
 *    - সবচেয়ে ভালো উপায় হলো ১টি ১০ ডলার এবং ১টি ৫ ডলার দেওয়া (কারণ ৫ ডলারের নোট অন্য ভাঙতির কাজে বেশি লাগে, তাই একে বাঁচিয়ে রাখতে হবে)।
 *    - যদি ১০ ডলার না থাকে, তবে ৩টি ৫ ডলার দেব।
 * ৫. যদি কোনো ধাপে ভাঙতি দেওয়ার মতো পর্যাপ্ত নোট না থাকে, তবে রিটার্ন False।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */