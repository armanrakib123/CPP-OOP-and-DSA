#include <iostream>

using namespace std;

class Solution {
public:
    bool isPerfectSquare(int num) {
        if (num < 1) return false;
        
        long long left = 1;
        long long right = num;
        
        while (left <= right) {
            long long mid = left + (right - left) / 2;
            long long square = mid * mid;
            
            if (square == num) {
                return true;
            } else if (square > num) {
                right = mid - 1; 
            } else {
                left = mid + 1;
            }
        }
        
        return false;
    }
};

int main() {
    int num1 = 16;
    int num2 = 14;
    
    Solution sol;
    cout << num1 << " is perfect square? " << (sol.isPerfectSquare(num1) ? "Yes" : "No") << endl; // Output: Yes
    cout << num2 << " is perfect square? " << (sol.isPerfectSquare(num2) ? "Yes" : "No") << endl; // Output: No
    
    return 0;
}
























/*
 * Problem: 367. Valid Perfect Square (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ধনাত্মক পূর্ণসংখ্যা `num` দেওয়া আছে। 
 * আপনাকে কোনো বিল্ট-ইন লাইব্রেরি ফাংশন (যেমন `sqrt`) ব্যবহার না করে বলতে হবে এটি একটি পূর্ণবর্গ সংখ্যা (Perfect Square) কিনা।
 * 
 * Optimal Approach (Binary Search):
 * ১. একটি পূর্ণবর্গ সংখ্যার বর্গমূল `x` অবশ্যই `1` থেকে `num` এর মধ্যে হবে।
 *    (আসলে `num / 2` এর মধ্যেই থাকে যদি `num > 4` হয়, তবে `1` থেকে `num` ধরা সহজ)।
 * ২. আমরা এই রেঞ্জের ওপর বাইনারি সার্চ চালাব।
 * ৩. `mid` বের করব। `mid * mid` কে `num` এর সাথে তুলনা করব। 
 *    - ওভারফ্লো এড়াতে `long long` ব্যবহার করব বা `num / mid == mid` এবং `num % mid == 0` চেক করব।
 * ৪. যদি `mid * mid == num` হয়, তবে এটি Perfect Square (True)।
 * ৫. যদি `mid * mid > num` হয়, তার মানে রুটটি ছোট হবে (`right = mid - 1`)।
 * ৬. যদি `mid * mid < num` হয়, তার মানে রুটটি বড় হবে (`left = mid + 1`)।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */