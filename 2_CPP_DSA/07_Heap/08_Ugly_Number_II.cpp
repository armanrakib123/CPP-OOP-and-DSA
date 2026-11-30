#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;


class Solution {
public:
    int nthUglyNumber(int n) {
        if (n == 1) return 1;
        
        priority_queue<long long, vector<long long>, greater<long long>> minHeap;
        unordered_set<long long> visited;
        
        minHeap.push(1);
        visited.insert(1);
        
        long long currentUgly = 1;
        vector<int> primes = {2, 3, 5};
        
        for (int i = 0; i < n; i++) {
            // সবচেয়ে ছোটটি বের করা
            currentUgly = minHeap.top();
            minHeap.pop();
            
            // ২, ৩ এবং ৫ দিয়ে গুণ করে নতুন সংখ্যা তৈরি
            for (int prime : primes) {
                long long newUgly = currentUgly * prime;
                
                // যদি আগে ভিজিট না করা হয়ে থাকে
                if (visited.find(newUgly) == visited.end()) {
                    visited.insert(newUgly);
                    minHeap.push(newUgly);
                }
            }
        }
        
        return currentUgly;
    }
};

int main() {
    Solution sol;
    cout << "10th Ugly Number: " << sol.nthUglyNumber(10) << endl; 
    // Output: 12 (Sequence: 1, 2, 3, 4, 5, 6, 8, 9, 10, 12)
    return 0;
}






















/*
 * Problem: 264. Ugly Number II (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Ugly Number হলো সেইসব পজিটিভ ইন্টিজার যাদের প্রাইম ফ্যাক্টর (prime factor) শুধুমাত্র 2, 3, অথবা 5।
 * 1 কে প্রথম Ugly Number ধরা হয়। আমাদের n-তম Ugly Number বের করতে হবে।
 * 
 * Optimal Approach (Min-Heap + Hash Set):
 * ১. একটি Min-Heap এবং একটি Hash Set ব্যবহার করব (ডুপ্লিকেট এড়াতে)।
 * ২. প্রথমে হিপে `1` পুশ করব।
 * ৩. লুপ চালিয়ে হিপ থেকে ছোটটি (top) পপ করব। এটিই আমাদের বর্তমান সবচেয়ে ছোট Ugly Number।
 * ৪. এই নাম্বারটিকে ২, ৩ এবং ৫ দিয়ে গুণ করে নতুন ৩টি Ugly Number তৈরি করব।
 * ৫. যদি নতুন সংখ্যাগুলো সেটে না থাকে, তবে সেটে অ্যাড করব এবং হিপেও পুশ করব।
 * ৬. এভাবে n বার পপ করার পর যে মানটি পাব, সেটিই হবে n-তম Ugly Number।
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */