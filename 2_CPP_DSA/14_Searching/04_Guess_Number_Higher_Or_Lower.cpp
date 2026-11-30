#include <iostream>

using namespace std;

int pickedNumber = 6;
int guess(int num) {
    if (num > pickedNumber) return -1;
    if (num < pickedNumber) return 1;
    return 0;
}


class Solution {
public:
    int guessNumber(int n) {
        int left = 1;
        int right = n;
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            int res = guess(mid);
            
            if (res == 0) {
                return mid; 
            } else if (res == -1) {
                right = mid - 1; 
            } else {
                left = mid + 1;
            }
        }
        
        return -1;
    }
};

int main() {
    int n = 10;
    
    Solution sol;
    cout << "Guessed Number is: " << sol.guessNumber(n) << endl; 
    
    return 0;
}




















/*
 * Problem: 374. Guess Number Higher or Lower (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমি 1 থেকে `n` এর মধ্যে একটি সংখ্যা বেছে নিয়েছি। আপনাকে সংখ্যাটি অনুমান করতে হবে।
 * আপনি `guess(num)` ফাংশন কল করতে পারেন, যা রিটার্ন করবে:
 *  -1: আপনার অনুমান আমার সংখ্যার চেয়ে বড় (Lower)।
 *   1: আপনার অনুমান আমার সংখ্যার চেয়ে ছোট (Higher)।
 *   0: আপনি সঠিক সংখ্যাটি পেয়ে গেছেন!
 * 
 * Optimal Approach (Binary Search):
 * ১. `left = 1`, `right = n`।
 * ২. `mid` বের করে `guess(mid)` কল করব।
 * ৩. যদি 0 আসে, তবে `mid` রিটার্ন করব।
 * ৪. যদি -1 আসে, তার মানে `mid` অনেক বড়, তাই বামে খুঁজব: `right = mid - 1`।
 * ৫. যদি 1 আসে, তার মানে `mid` ছোট, তাই ডানে খুঁজব: `left = mid + 1`।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */