#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maxPerformance(int n, vector<int>& speed, vector<int>& efficiency, int k) {
        vector<pair<int, int>> engineers;
        for (int i = 0; i < n; i++) {
            engineers.push_back({efficiency[i], speed[i]});
        }
        
        // Efficiency অনুযায়ী বড় থেকে ছোট সাজানো
        sort(engineers.rbegin(), engineers.rend());
        
        priority_queue<int, vector<int>, greater<int>> minHeap;
        long long totalSpeed = 0;
        long long maxPerf = 0;
        int MOD = 1e9 + 7;
        
        for (auto& eng : engineers) {
            int currEfficiency = eng.first;
            int currSpeed = eng.second;
            
            totalSpeed += currSpeed;
            minHeap.push(currSpeed);
            
            // K জনের বেশি হলে সবচেয়ে কম স্পিড বাদ দেওয়া
            if (minHeap.size() > k) {
                totalSpeed -= minHeap.top();
                minHeap.pop();
            }
            
            // পারফরম্যান্স হিসাব করা
            maxPerf = max(maxPerf, totalSpeed * currEfficiency);
        }
        
        return maxPerf % MOD;
    }
};

int main() {
    int n = 6;
    vector<int> speed = {2, 10, 3, 1, 5, 8};
    vector<int> efficiency = {5, 4, 3, 9, 7, 2};
    int k = 2;
    
    Solution sol;
    cout << "Maximum Performance: " << sol.maxPerformance(n, speed, efficiency, k) << endl; 
    // Output: 60 (Select engineers with speed 10(eff 4) and 5(eff 7). Total speed = 15, min eff = 4. 15 * 4 = 60)
    
    return 0;
}



























/*
 * Problem: 1383. Maximum Performance of a Team (LeetCode Hard) - **FAANG Hard**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের কাছে N জন ইঞ্জিনিয়ার আছে, যাদের স্পিড (speed) এবং এফিসিয়েন্সি (efficiency) দেওয়া আছে। 
 * আমাদের সর্বোচ্চ K জনের একটি টিম বানাতে হবে যেন টিমের পারফরম্যান্স সর্বোচ্চ হয়।
 * 
 * Performance = (Sum of Speeds of team) * (Minimum Efficiency among team)
 * 
 * Optimal Approach (Sorting + Min-Heap):
 * এটি হুবহু "Minimum Cost to Hire K Workers" এর মতো।
 * 
 * ১. যেহেতু পারফরম্যান্স ন্যূনতম এফিসিয়েন্সির ওপর নির্ভর করে, তাই আমরা ইঞ্জিনিয়ারদের এফিসিয়েন্সি অনুযায়ী বড় থেকে ছোট সাজাব (Sort Descending by Efficiency)।
 *    এর ফলে আমরা যে ইঞ্জিনিয়ারের কাছে আছি, তার এফিসিয়েন্সিই হবে টিমের ন্যূনতম এফিসিয়েন্সি।
 * ২. একটি Min-Heap ব্যবহার করে টিমে সর্বোচ্চ K জনের স্পিড ট্র্যাক করব এবং মোট স্পিড (totalSpeed) মেইনটেইন করব।
 * ৩. প্রতি ধাপে আমরা বর্তমান ইঞ্জিনিয়ারকে টিমে নেব (হিপে পুশ করব এবং totalSpeed বাড়াব)।
 * ৪. যদি টিমের সাইজ K এর বেশি হয়ে যায়, তবে হিপ থেকে সবচেয়ে কম স্পিডওয়ালা ইঞ্জিনিয়ারকে বের করে দেব (totalSpeed কমাব)।
 * ৫. প্রতি ধাপে পারফরম্যান্স (totalSpeed * current_efficiency) হিসাব করে সর্বোচ্চটি সেভ করব।
 * 
 * Time Complexity: O(N log N + N log K)
 * Space Complexity: O(N + K)
 */