#include <iostream>

using namespace std;


class Solution {
public:
    int integerReplacement(int n) {
        long long num = n; // ওভারফ্লো এড়ানোর জন্য
        int operations = 0;
        
        while (num > 1) {
            if (num % 2 == 0) {
                num >>= 1; // 2 দিয়ে ভাগ
            } else {
                if (num == 3 || (num & 3) == 1) { // 3 অথবা শেষে 01 থাকলে
                    num--;
                } else { // শেষে 11 থাকলে
                    num++;
                }
            }
            operations++;
        }
        
        return operations;
    }
};

int main() {
    int n = 8;
    int n2 = 7;
    
    Solution sol;
    cout << "Operations for " << n << ": " << sol.integerReplacement(n) << endl; 
    // Output: 3 (8 -> 4 -> 2 -> 1)
    
    cout << "Operations for " << n2 << ": " << sol.integerReplacement(n2) << endl; 
    // Output: 4 (7 -> 8 -> 4 -> 2 -> 1)
    
    return 0;
}






















/*
 * Problem: 397. Integer Replacement (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ধনাত্মক পূর্ণসংখ্যা `n` দেওয়া আছে। আপনি নিচের অপারেশনগুলো করতে পারেন:
 * - যদি `n` জোড় (even) হয়, তবে তাকে 2 দিয়ে ভাগ করবেন (`n / 2`)।
 * - যদি `n` বিজোড় (odd) হয়, তবে আপনি `n + 1` অথবা `n - 1` করতে পারবেন।
 * `n` কে 1 বানাতে সর্বনিম্ন কয়টি অপারেশন লাগবে?
 * 
 * Optimal Approach (Greedy + Bit Manipulation):
 * ১. জোড় হলে সরাসরি ২ দিয়ে ভাগ (right shift `n >>= 1`)।
 * ২. বিজোড় হলে আমাদের ডিসিশন নিতে হবে `n+1` করব নাকি `n-1`।
 * ৩. Greedy Choice: আমরা চাই সংখ্যাটিকে এমনভাবে বানাতে যেন সেটি বেশিবার ২ দিয়ে ভাগ করা যায় (অর্থাৎ শেষে বেশি 0 থাকে)।
 *    - যদি `n == 3` হয়, তবে `n - 1 = 2` করব (বিশেষ কেস)।
 *    - অন্যথায়, যদি `n % 4 == 1` হয় (বা `n & 3 == 1`), তবে `n - 1` করব।
 *    - যদি `n % 4 == 3` হয় (বা `n & 3 == 3`), তবে `n + 1` করব (এতে পরের ধাপে বেশি 0 পাওয়া যাবে, যেমন 7+1 = 8)।
 * ৪. ওভারফ্লো এড়াতে `long long` ব্যবহার করা নিরাপদ, বিশেষ করে `n = 2^31 - 1` এর জন্য।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */