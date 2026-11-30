#include <iostream>

using namespace std;

class Solution {
public:
    int arrangeCoins(int n) {
        long long left = 1;
        long long right = n;
        
        while (left <= right) {
            long long mid = left + (right - left) / 2;
            
            long long total_coins = mid * (mid + 1) / 2;
            
            if (total_coins == n) {
                return mid;
            } else if (total_coins > n) {
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }
        
        return right;
    }
};

int main() {
    int n = 5;
    
    Solution sol;
    cout << "Complete rows for " << n << " coins: " << sol.arrangeCoins(n) << endl; 
    // Output: 2 (Row 1: 1 coin, Row 2: 2 coins. Total 3 coins. 2 coins remaining, not enough for Row 3)
    
    return 0;
}





















/*
 * Problem: 441. Arranging Coins (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে `n` টি কয়েন আছে। আপনি এগুলো দিয়ে একটি সিঁড়ি (staircase) বানাতে চান। 
 * ১ নং সারিতে ১টি কয়েন, ২ নং সারিতে ২টি কয়েন, i নং সারিতে i টি কয়েন থাকবে।
 * সম্পূর্ণ পূর্ণ হওয়া সারির (complete rows) সংখ্যা কত হবে?
 * 
 * Optimal Approach (Binary Search):
 * আমরা জানি `k` টি সারি পূর্ণ করতে মোট কয়েন লাগে: `sum = k * (k + 1) / 2`
 * আমাদের এমন সর্বোচ্চ `k` বের করতে হবে যার জন্য `k * (k + 1) / 2 <= n` হয়।
 * 
 * ১. `left = 1`, `right = n` (অবশ্যই n এর রুট পর্যন্ত হলে ভালো, কিন্তু n ধরলেও সমস্যা নেই)।
 * ২. `mid` বের করব এবং `k = mid` ধরে মোট কয়েন হিসাব করব।
 *    - ওভারফ্লো এড়াতে `k * (k + 1) / 2` হিসাব করার সময় `long long` ব্যবহার করব।
 * ৩. যদি `total_coins == n` হয়, তবে `mid` টাই উত্তর।
 * ৪. যদি `total_coins > n` হয়, তার মানে আমাদের কাছে এত কয়েন নেই, তাই সারি কমাতে হবে (`right = mid - 1`)।
 * ৫. যদি `total_coins < n` হয়, তার মানে আমরা আরও সারি বানাতে পারি (`left = mid + 1`)। 
 *    কিন্তু যেহেতু এটি একটি সম্ভাব্য উত্তর হতে পারে, তাই আমরা এটি মাথায় রাখব (বা লুপ শেষে `right` কেই রিটার্ন করব)।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */