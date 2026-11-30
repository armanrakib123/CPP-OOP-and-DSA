#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = profits.size();
        vector<pair<int, int>> projects; // {capital, profit}
        
        for (int i = 0; i < n; i++) {
            projects.push_back({capital[i], profits[i]});
        }
        
        // Capital অনুযায়ী ছোট থেকে বড় সাজানো
        sort(projects.begin(), projects.end());
        
        priority_queue<int> maxHeap;
        int i = 0;
        
        // K টি প্রজেক্ট করা যাবে
        while (k--) {
            // বর্তমান মূলধন w দিয়ে যেসব প্রজেক্ট করা সম্ভব তাদের লাভ হিপে পুশ করা
            while (i < n && projects[i].first <= w) {
                maxHeap.push(projects[i].second);
                i++;
            }
            
            // যদি করার মতো কোনো প্রজেক্ট না থাকে
            if (maxHeap.empty()) {
                break;
            }
            
            // সবচেয়ে লাভজনক প্রজেক্টটি করা
            w += maxHeap.top();
            maxHeap.pop();
        }
        
        return w;
    }
};

int main() {
    int k = 2, w = 0;
    vector<int> profits = {1, 2, 3};
    vector<int> capital = {0, 1, 1};
    
    Solution sol;
    cout << "Maximized Capital: " << sol.findMaximizedCapital(k, w, profits, capital) << endl; 
    // Output: 4 
    // (প্রথমে 0 ক্যাপিটাল দিয়ে profit 1 এর কাজ করব। w=1 হবে। তারপর 1 ক্যাপিটাল দিয়ে profit 3 এর কাজ করব। w=1+3=4 হবে।)
    
    return 0;
}























/*
 * Problem: 502. IPO (LeetCode Hard) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে `w` পরিমাণ প্রারম্ভিক মূলধন (initial capital) আছে এবং আপনি সর্বোচ্চ `k` টি প্রজেক্ট করতে পারবেন।
 * প্রতিটি প্রজেক্ট শুরু করতে একটি ন্যূনতম মূলধন (capital) লাগে এবং সেটি শেষ হলে আপনি একটি লাভ (profit) পাবেন যা আপনার মূলধনের সাথে যুক্ত হবে।
 * আমাদের এমনভাবে প্রজেক্ট বাছাই করতে হবে যেন সবশেষে মোট মূলধন সর্বোচ্চ (Maximum Capital) হয়।
 * 
 * Optimal Approach (Two Heaps / Sorting + Max-Heap):
 * যেহেতু আমরা সর্বোচ্চ লাভ চাই, এটি একটি Greedy প্রবলেম এবং Max-Heap পারফেক্ট। 
 * ১. প্রথমে প্রজেক্টগুলোকে তাদের মূলধন (capital) অনুযায়ী ছোট থেকে বড় সাজাব (যাতে আমরা আমাদের বর্তমান মূলধন দিয়ে কোন প্রজেক্টগুলো করতে পারব তা সহজে খুঁজে পাই)।
 * ২. একটি Max-Heap নেব যেখানে শুধু লাভ (profits) জমা হবে।
 * ৩. `k` বার লুপ চালাব:
 *    - আমাদের বর্তমান মূলধন (w) দিয়ে যতগুলো প্রজেক্ট শুরু করা সম্ভব, তাদের সবগুলোর লাভ Max-Heap এ পুশ করব।
 *    - যদি হিপ খালি থাকে, তার মানে আমরা আর কোনো প্রজেক্ট শুরু করার মতো মূলধন নেই। লুপ ব্রেক করব।
 *    - হিপ থেকে সবচেয়ে বড় লাভটি পপ করে আমাদের মূলধনের (w) সাথে যোগ করব।
 * 
 * Time Complexity: O(N log N + K log N)
 * Space Complexity: O(N)
 */