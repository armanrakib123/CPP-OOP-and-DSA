#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;


class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        vector<int> freq(26, 0);
        int maxFreq = 0;
        
        // ফ্রিকোয়েন্সি বের করা
        for (char c : tasks) {
            freq[c - 'A']++;
            maxFreq = max(maxFreq, freq[c - 'A']);
        }
        
        // কতগুলো টাস্কের ফ্রিকোয়েন্সি সর্বোচ্চ ফ্রিকোয়েন্সির সমান
        int countMaxFreq = 0;
        for (int f : freq) {
            if (f == maxFreq) {
                countMaxFreq++;
            }
        }
        
        // গাণিতিক সূত্র ব্যবহার করে পার্টগুলোর সংখ্যা হিসাব
        int partCount = maxFreq - 1;
        int partLength = n - (countMaxFreq - 1);
        int emptySlots = partCount * partLength;
        int availableTasks = tasks.size() - (maxFreq * countMaxFreq);
        int idles = max(0, emptySlots - availableTasks);
        
        return tasks.size() + idles;
    }
};

int main() {
    Solution sol;
    vector<char> tasks = {'A','A','A','B','B','B'};
    int n = 2;
    cout << "Least Interval: " << sol.leastInterval(tasks, n) << endl; // Output: 8 (A -> B -> idle -> A -> B -> idle -> A -> B)
    return 0;
}






















/*
 * Problem: 621. Task Scheduler (LeetCode Medium) - **FAANG Essential**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু টাস্ক (A-Z) দেওয়া আছে এবং একটি কুলডাউন পিরিয়ড `n` দেওয়া আছে।
 * একই ধরনের দুটি টাস্কের মাঝে কমপক্ষে `n` সেকেন্ড বিরতি বা অন্য কোনো টাস্ক থাকতে হবে। 
 * আমাদের মোট কত ন্যূনতম সময় লাগবে সব টাস্ক শেষ করতে তা বের করতে হবে।
 * 
 * Optimal Approach (Greedy / Math):
 * সবচেয়ে বেশি ফ্রিকোয়েন্সি থাকা টাস্কটিকে আগে সাজাতে হবে।
 * ধরুন, 'A' সবচেয়ে বেশি ৩ বার আছে, আর n = 2।
 * আমরা 'A' গুলোকে এভাবে সাজাব: A _ _ A _ _ A
 * এখানে মোট ২টি খালি স্লট (slot) আছে প্রতিটি 'A' এর মাঝে।
 * খালি স্লটের সংখ্যা = (max_freq - 1) * n
 * এরপর আমরা অন্যান্য টাস্ক দিয়ে এই খালি স্লটগুলো পূরণ করব।
 * যদি টাস্ক সংখ্যা খালি স্লটের চেয়ে বেশি হয়, তবে কোনো অলস সময় (idle time) থাকবে না, সরাসরি টাস্কের মোট সাইজই হবে উত্তর।
 * 
 * Time Complexity: O(N) - যেখানে N হলো টাস্ক সংখ্যা।
 * Space Complexity: O(1) - ফ্রিকোয়েন্সি ম্যাপের সাইজ সর্বোচ্চ ২৬ হবে।
 */