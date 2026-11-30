#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<int> deckRevealedIncreasing(vector<int>& deck) {
        int n = deck.size();
        sort(deck.begin(), deck.end()); // Step 1: Sort the deck
        
        queue<int> q;
        for (int i = 0; i < n; i++) {
            q.push(i); // Step 2: Queue containing indices
        }
        
        vector<int> result(n);
        
        for (int card : deck) {
            // sorted ডেকের সবচেয়ে ছোট কার্ডটি কিউয়ের প্রথম ফ্রি ইনডেক্সে বসবে
            result[q.front()] = card;
            q.pop();
            
            // কিউয়ের পরবর্তী ইনডেক্সটিকে পেছনে পাঠিয়ে দেওয়া
            if (!q.empty()) {
                q.push(q.front());
                q.pop();
            }
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<int> deck = {17,13,11,2,3,5,7};
    vector<int> res = sol.deckRevealedIncreasing(deck);
    
    cout << "Revealed Order: ";
    for (int x : res) cout << x << " ";
    // Output: 2 13 3 11 5 17 7
    return 0;
}






















/*
 * Problem: 950. Reveal Cards In Increasing Order (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের একটি কার্ডের ডেক দেওয়া আছে। আমাদের এটিকে এমনভাবে সাজাতে হবে যেন:
 * ১. ডেকের ওপরের কার্ডটি তুলে টেবিল এ রাখি (reveal করি)।
 * ২. পরবর্তী ওপরের কার্ডটি টেবিল এ না রেখে ডেকের একদম নিচে পাঠিয়ে দিই।
 * ৩. এভাবে পুনরাবৃত্তি করলে টেবিলের কার্ডগুলো যেন ছোট থেকে বড় (increasing) অর্ডারে সাজানো থাকে।
 * 
 * এটি আসলে একটি সিমুলেশন প্রবলেম। আমরা বিপরীত দিক থেকে চিন্তা করতে পারি অথবা ইনডেক্স সিমুলেশন করতে পারি।
 * 
 * Optimal Approach (Using Queue for Index Simulation):
 * ১. প্রথমে কার্ডের ডেকটিকে ছোট থেকে বড় ক্রমানুসারে (sorted) সাজাব।
 * ২. একটি Queue নেব যাতে 0 থেকে n-1 পর্যন্ত ইনডেক্সগুলো থাকবে।
 * ৩. Sorted ডেক থেকে একটি করে কার্ড নেব এবং Queue থেকে একটি ইনডেক্স বের করে রেজাল্ট অ্যারের ওই পজিশনে বসাব।
 * ৪. এরপর Queue এর পরবর্তী ইনডেক্সটিকে পপ করে আবার Queue এর পেছনে পুশ করে দেব (সিমুলেশন অনুযায়ী)।
 * 
 * Time Complexity: O(N log N) - Sorting এর জন্য।
 * Space Complexity: O(N) - Queue এবং রেজাল্ট অ্যারের জন্য।
 */