#include <iostream>
#include <string>
#include <queue>

using namespace std;


class Solution {
public:
    string predictPartyVictory(string senate) {
        queue<int> rad, dir;
        int n = senate.length();
        
        // Step 1: ইনডেক্সগুলো নিজ নিজ Queue তে রাখা
        for (int i = 0; i < n; i++) {
            if (senate[i] == 'R') {
                rad.push(i);
            } else {
                dir.push(i);
            }
        }
        
        // Step 2: রাউন্ড রবিন খেলা শুরু
        while (!rad.empty() && !dir.empty()) {
            int rIndex = rad.front();
            int dIndex = dir.front();
            
            rad.pop();
            dir.pop();
            
            // যার 인ডেক্স ছোট, সে জয়ী এবং সে পরের রাউন্ডের জন্য আবার পেছনে যুক্ত হবে
            if (rIndex < dIndex) {
                rad.push(rIndex + n); 
            } else {
                dir.push(dIndex + n);
            }
        }
        
        // শেষে যার Queue তে লোক বেঁচে আছে, সেই দল জয়ী
        return rad.size() > 0 ? "Radiant" : "Dire";
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    cout << "Victory for 'RD': " << sol.predictPartyVictory("RD") << endl; // Output: Radiant
    cout << "Victory for 'RDD': " << sol.predictPartyVictory("RDD") << endl; // Output: Dire
    return 0;
}






















/*
 * Problem: 649. Dota2 Senate (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * ডটা ২ গেমের একটি কাল্পনিক সেনেট রুল। 
 * দুটি দল আছে: Radiant (R) এবং Dire (D)। 
 * রাউন্ড-রবিন অর্ডারে তারা সুযোগ পাবে। একজন সেনেটর চাইলে বিপরীত দলের একজন সেনেটরকে ব্যান (Ban) করতে পারে 
 * অথবা যদি বিরোধী দলের কেউ না থাকে, তবে গেম জিতে যেতে পারে। 
 * যেহেতু সবার আগে যে আসবে, সে বিরোধী দলের সবচেয়ে প্রথম জনকে ব্যান করবে (Greedy approach), 
 * তাই আমরা Queue ব্যবহার করব।
 * 
 * Optimal Approach (Two Queues):
 * আমরা দুটি Queue নেব: `rad` এবং `dir`। 
 * স্ট্রিং ট্রাভার্স করে R এবং D এর ইনডেক্সগুলো নিজ নিজ Queue তে পুশ করব।
 * এরপর লুপ চালিয়ে (যতক্ষণ দুটিতেই ডেটা আছে):
 * - Radiant এর প্রথম জন (`rIndex`) এবং Dire এর প্রথম জন (`dIndex`) কে পপ করব।
 * - যার ইনডেক্স ছোট (যে আগে সুযোগ পেয়েছে), সে অন্যজনকে ব্যান করবে।
 * - বিজয়ী সেনেটরটিকে আমরা আবার Queue এর পেছনে পুশ করব, কিন্তু তার 인ডেক্সের সাথে `n` (মোট সাইজ) যোগ করে দেব, 
 *   যাতে সে পরের রাউন্ডে সবার শেষে সুযোগ পায়।
 * 
 * Time Complexity: O(n) - যেখানে n হলো স্ট্রিংয়ের সাইজ।
 * Space Complexity: O(n) - দুটি Queue এর জন্য।
 */