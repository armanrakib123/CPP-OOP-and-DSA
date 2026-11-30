#include <iostream>

using namespace std;

int badVersion = 4;
bool isBadVersion(int version) {
    return version >= badVersion;
}


class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1;
        int right = n;
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (isBadVersion(mid)) {
                right = mid; 
            } else {
                left = mid + 1;
            }
        }
        
        return left; 
    }
};

int main() {
    int n = 5;
    
    Solution sol;
    cout << "First Bad Version is: " << sol.firstBadVersion(n) << endl; 
    
    return 0;
}

















/*
 * Problem: 278. First Bad Version (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে 1 থেকে `n` পর্যন্ত প্রোডাক্টের ভার্সন আছে। 
 * যদি একটি ভার্সন খারাপ (bad) হয়, তবে তার পরের সবগুলো ভার্সনই খারাপ হবে।
 * আপনাকে সর্বনিম্ন API কল করে প্রথম খারাপ ভার্সনটি (First Bad Version) বের করতে হবে।
 * 
 * Optimal Approach (Binary Search):
 * ১. `left = 1`, `right = n`।
 * ২. `mid` বের করে চেক করব `isBadVersion(mid)`।
 * ৩. যদি True হয়, তার মানে এটি একটি খারাপ ভার্সন। কিন্তু এটিই যে "প্রথম" খারাপ ভার্সন, তার গ্যারান্টি নেই। 
 *    এর বামেও খারাপ থাকতে পারে। তাই আমরা ডানদিক বাদ দিয়ে বামদিকে খুঁজব: `right = mid`।
 * ৪. যদি False হয়, তার মানে `mid` পর্যন্ত সব ঠিক আছে। প্রথম খারাপ ভার্সন অবশ্যই ডানে আছে। 
 *    তাই `left = mid + 1`।
 * ৫. লুপ শেষে `left` (বা `right`) পয়েন্টারটি প্রথম খারাপ ভার্সনে গিয়ে থামবে।
 * 
 * Time Complexity: O(log N)
 * Space Complexity: O(1)
 */