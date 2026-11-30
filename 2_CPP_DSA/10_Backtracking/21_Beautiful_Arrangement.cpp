#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    int count = 0;

    void backtrack(int n, int pos, vector<bool>& visited) {
        // Base case: সবগুলো পজিশনে সংখ্যা বসানো শেষ
        if (pos > n) {
            count++;
            return;
        }
        
        for (int i = 1; i <= n; i++) {
            if (!visited[i]) {
                // শর্ত চেক (Pruning)
                if (i % pos == 0 || pos % i == 0) {
                    visited[i] = true;
                    
                    backtrack(n, pos + 1, visited);
                    
                    visited[i] = false; // Backtrack
                }
            }
        }
    }

public:
    int countArrangement(int n) {
        count = 0;
        vector<bool> visited(n + 1, false);
        backtrack(n, 1, visited);
        return count;
    }
};

int main() {
    int n = 3;
    
    Solution sol;
    cout << "Beautiful Arrangements for n=" << n << ": " << sol.countArrangement(n) << endl; 
    // Output: 3 
    // (1, 2, 3), (2, 1, 3), (3, 2, 1)
    
    return 0;
}





















/*
 * Problem: 526. Beautiful Arrangement (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * 1 থেকে `n` পর্যন্ত সংখ্যাগুলো দিয়ে এমন কতগুলো পারমুটেশন (permutation) তৈরি করা যায়, 
 * যেখানে প্রতিটি `i`-তম পজিশনের (1-indexed) সংখ্যাটি `nums[i]` হয় নিচের যেকোনো একটি শর্ত মেনে চলবে:
 * 1. `nums[i] % i == 0` (সংখ্যাটি পজিশন দিয়ে বিভাজ্য)
 * 2. `i % nums[i] == 0` (পজিশনটি সংখ্যা দিয়ে বিভাজ্য)
 * 
 * Optimal Approach (Backtracking with Visited Array):
 * এটি মূলত Permutations প্রবলেমটির একটি অপ্টিমাইজড রূপ।
 * ১. আমরা ১ থেকে `n` পর্যন্ত পজিশনগুলোতে (index `i = 1` থেকে) সংখ্যা বসানোর চেষ্টা করব।
 * ২. একটি `visited` অ্যারে রাখব যেন একই সংখ্যা দুইবার না বসে।
 * ৩. যদি সংখ্যাটি শর্ত পূরণ করে, তবেই আমরা उसे বসাব এবং `solve(i + 1)` কল করব। শর্ত না মানলে কল করব না (Pruning)।
 * ৪. যখন `i > n` হবে, তখন আমরা একটি ভ্যালিড অ্যারেঞ্জমেন্ট পেয়েছি।
 * 
 * Time Complexity: O(K) - যেখানে K হলো ভ্যালিড অ্যারেঞ্জমেন্টের সংখ্যা। Pruning এর কারণে এটি O(N!) এর চেয়ে অনেক দ্রুত।
 * Space Complexity: O(N) - Visited array এবং recursion stack।
 */