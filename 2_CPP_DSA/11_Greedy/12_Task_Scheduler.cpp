#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;


class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        vector<int> counts(26, 0);
        int max_freq = 0;
        int max_count = 0; // কতগুলো টাস্কের ফ্রিকোয়েন্সি ম্যাক্সিমাম?
        
        for (char task : tasks) {
            counts[task - 'A']++;
            if (counts[task - 'A'] > max_freq) {
                max_freq = counts[task - 'A'];
                max_count = 1;
            } else if (counts[task - 'A'] == max_freq) {
                max_count++;
            }
        }
        
        // ফাঁকা জায়গা (slots) হিসাব
        int part_count = max_freq - 1;
        int part_length = n - (max_count - 1);
        int empty_slots = part_count * part_length;
        
        int available_tasks = tasks.size() - max_freq * max_count;
        int idles = max(0, empty_slots - available_tasks);
        
        return tasks.size() + idles;
    }
};

int main() {
    vector<char> tasks = {'A', 'A', 'A', 'B', 'B', 'B'};
    int n = 2;
    
    Solution sol;
    cout << "Minimum intervals required: " << sol.leastInterval(tasks, n) << endl; 
    // Output: 8 (A -> B -> idle -> A -> B -> idle -> A -> B)
    
    return 0;
}





















/*
 * Problem: 621. Task Scheduler (LeetCode Medium) - **FAANG Math & Greedy**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু টাস্ক (A to Z) এবং একটি Cooldown `n` দেওয়া আছে। 
 * একই টাস্ক আবার করতে চাইলে মাঝখানে অন্তত `n` টি সময়ের ব্যবধান (idle time) থাকতে হবে। 
 * সবগুলো টাস্ক শেষ করতে সর্বনিম্ন কত সময় লাগবে?
 * 
 * Optimal Approach (Greedy / Mathematical):
 * ১. প্রথমে যে টাস্কের ফ্রিকোয়েন্সি সবচেয়ে বেশি, তাকে দিয়ে শুরু করতে হবে (কারণ তার জন্যই সবচেয়ে বেশি Cooldown লাগবে)।
 * ২. ধরি 'A' সবচেয়ে বেশি বার আছে (`max_freq`)।
 * ৩. 'A' গুলোকে বসানোর পর মাঝখানে কতগুলো ফাঁকা জায়গা (slots) তৈরি হয়?
 *    Slots = `(max_freq - 1) * n`। 
 *    (উদাহরণ: A 3 বার আছে এবং n=2। A _ _ A _ _ A। এখানে 2 টি গ্যাপ, প্রতিটিতে 2টি ফাঁকা)।
 * ৪. এরপর বাকি টাস্কগুলো দিয়ে ওই ফাঁকা জায়গাগুলো পূরণ করতে হবে।
 *    `available_tasks = total_tasks - max_freq`
 *    `idle_time = max(0, slots - available_tasks)` (যদি ফাঁকা জায়গা থেকে যায় তবে আইডল টাইম)।
 * ৫. Total Time = Total Tasks + Idle Time।
 * 
 * Time Complexity: O(N) - N হলো টাস্কের সংখ্যা।
 * Space Complexity: O(1) - 26 সাইজের অ্যারে।
 */