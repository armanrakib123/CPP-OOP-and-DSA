#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> result;
        int i = 0;
        int n = intervals.size();
        
        // ১. newInterval এর আগে যেগুলোর সাথে ওভারল্যাপ নেই, সেগুলোকে যোগ করা
        while (i < n && intervals[i][1] < newInterval[0]) {
            result.push_back(intervals[i]);
            i++;
        }
        
        // ২. ওভারল্যাপ হলে মার্জ করা
        while (i < n && intervals[i][0] <= newInterval[1]) {
            newInterval[0] = min(newInterval[0], intervals[i][0]); // Min Start
            newInterval[1] = max(newInterval[1], intervals[i][1]); // Max End
            i++;
        }
        // মার্জ শেষে চূড়ান্ত ইন্টারভালটি যোগ করা
        result.push_back(newInterval);
        
        // ৩. বাকি সবগুলো ইন্টারভাল যোগ করা
        while (i < n) {
            result.push_back(intervals[i]);
            i++;
        }
        
        return result;
    }
};

int main() {
    vector<vector<int>> intervals = {{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}};
    vector<int> newInterval = {4, 8};
    
    Solution sol;
    vector<vector<int>> res = sol.insert(intervals, newInterval);
    
    cout << "After Insert and Merge:\n";
    for (auto& iv : res) {
        cout << "[" << iv[0] << ", " << iv[1] << "] ";
    }
    cout << endl;
    // Output: [1, 2] [3, 10] [12, 16] 
    
    return 0;
}





















/*
 * Problem: 57. Insert Interval (LeetCode Medium) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আগে থেকেই সর্ট করা এবং নন-ওভারল্যাপিং কিছু ইন্টারভাল দেওয়া আছে। 
 * একটি নতুন ইন্টারভাল `newInterval` দেওয়া হলো। এটিকে সঠিক জায়গায় ইনসার্ট করতে হবে 
 * এবং যদি ওভারল্যাপ হয় তবে মার্জ করতে হবে।
 * 
 * Optimal Approach (Greedy One-Pass O(N)):
 * যেহেতু অ্যারেটি আগে থেকেই সর্ট করা, আমাদের আবার সর্ট করার দরকার নেই O(N log N) এ। আমরা O(N) এ করতে পারি।
 * ১. `newInterval` এর আগের সবগুলো ইন্টারভাল (যাদের `end` < `newInterval[0]`) সরাসরি রেজাল্টে পুশ করব।
 * ২. যতক্ষণ ওভারল্যাপ করবে (অর্থাৎ বর্তমান `intervals[i][0] <= newInterval[1]`), 
 *    ততক্ষণ আমরা `newInterval` কে আপডেট করে মার্জ করব।
 *    `newStart = min(newStart, currentStart)`, `newEnd = max(newEnd, currentEnd)`।
 *    লুপ শেষে এই আপডেটেড `newInterval` টি রেজাল্টে পুশ করব।
 * ৩. এরপর বাকি থাকা সবগুলো ইন্টারভাল (যাদের `start` > `newInterval[1]`) রেজাল্টে পুশ করব।
 * 
 * Time Complexity: O(N) - একবার লুপ চালানো।
 * Space Complexity: O(N) - আউটপুটের জন্য।
 */