#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;


class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        unordered_map<char, int> freqMap;
        for (char c : tasks) {
            freqMap[c]++;
        }
        
        priority_queue<int> maxHeap;
        for (auto& entry : freqMap) {
            maxHeap.push(entry.second);
        }
        
        // Queue to store {remaining_frequency, available_time}
        queue<pair<int, int>> q;
        int time = 0;
        
        while (!maxHeap.empty() || !q.empty()) {
            time++;
            
            if (!maxHeap.empty()) {
                int count = maxHeap.top() - 1;
                maxHeap.pop();
                
                // যদি আরও টাস্ক বাকি থাকে, তবে কুলডাউনের জন্য কিউতে পাঠানো
                if (count > 0) {
                    q.push({count, time + n});
                }
            }
            
            // যদি কিউয়ের সামনের টাস্কের কুলডাউন শেষ হয়
            if (!q.empty() && q.front().second == time) {
                maxHeap.push(q.front().first);
                q.pop();
            }
        }
        
        return time;
    }
};

int main() {
    Solution sol;
    vector<char> tasks = {'A','A','A','B','B','B'};
    int n = 2;
    cout << "Least Interval (Heap approach): " << sol.leastInterval(tasks, n) << endl; 
    // Output: 8
    return 0;
}























/*
 * Problem: 621. Task Scheduler (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এই সমস্যাটি আমরা Queue মডিউলেও Greedy/Math দিয়ে সমাধান করেছি। তবে এটি Max-Heap ব্যবহার করেও দারুণভাবে সমাধান করা যায়।
 * আমাদের কিছু টাস্ক (A-Z) এবং একটি কুলডাউন পিরিয়ড `n` দেওয়া আছে। 
 * 
 * Optimal Approach (Max-Heap + Queue):
 * ১. প্রথমে প্রতিটি টাস্কের ফ্রিকোয়েন্সি বের করে একটি Max-Heap এ রাখব (যাতে সবচেয়ে বেশিবার আসা টাস্কটি আগে প্রসেস করতে পারি)।
 * ২. একটি Queue ব্যবহার করব কুলডাউন ট্র্যাক করার জন্য। Queue তে আমরা `{অবশিষ্ট_ফ্রিকোয়েন্সি, কোন_সময়ে_অ্যাভেইলেবল_হবে}` রাখব।
 * ৩. প্রতি ইউনিটে (সময়ে) আমরা হিপ থেকে একটি টাস্ক পপ করে প্রসেস করব (ফ্রিকোয়েন্সি ১ কমাব)। 
 * ৪. যদি টাস্কটির ফ্রিকোয়েন্সি 0 এর বেশি থাকে, তবে اسے Queue তে রেখে দেব এবং `current_time + n` সময় সেট করে দেব।
 * ৫. যদি Queue এর ফ্রন্টে থাকা টাস্কটির কুলডাউন শেষ হয়ে যায় (`current_time == available_time`), তবে اسے আবার হিপে পুশ করব।
 * 
 * Time Complexity: O(N) - কারণ হিপের সাইজ সর্বোচ্চ ২৬ হতে পারে (O(1) heap operations)।
 * Space Complexity: O(1)
 */