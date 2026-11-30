#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<int> findRightInterval(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<int> result(n, -1);
        
        map<int, int> start_map;
        
        for (int i = 0; i < n; i++) {
            start_map[intervals[i][0]] = i;
        }
        
        for (int i = 0; i < n; i++) {
            int end_point = intervals[i][1];
            
            auto it = start_map.lower_bound(end_point);
            
            if (it != start_map.end()) {
                result[i] = it->second; 
            }
        }
        
        return result;
    }
};

int main() {
    vector<vector<int>> intervals = {{3, 4}, {2, 3}, {1, 2}};
    
    Solution sol;
    vector<int> res = sol.findRightInterval(intervals);
    
    cout << "Right Intervals:\n";
    for (int index : res) {
        cout << index << " ";
    }
    cout << endl;
    // Output: -1 0 1
    
    return 0;
}





















/*
 * Problem: 436. Find Right Interval (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু ইন্টারভাল `[start, end]` দেওয়া আছে। প্রতিটি ইন্টারভালের জন্য একটি "Right Interval" খুঁজতে হবে।
 * "Right Interval" হলো এমন একটি ইন্টারভাল যার `start` বর্তমান ইন্টারভালের `end` এর চেয়ে বড় বা সমান (`start_j >= end_i`) 
 * এবং এই শর্তটি পূরণকারী ইন্টারভালগুলোর মধ্যে যার `start` সবচেয়ে ছোট।
 * যদি এমন কোনো ইন্টারভাল না থাকে, তবে -1 রিটার্ন করো। 
 * 
 * Optimal Approach (Sorting + Binary Search / Map):
 * ১. যেহেতু আমাদের `start` পয়েন্টগুলো নিয়ে কাজ, তাই আমরা `start` পয়েন্ট এবং তাদের অরিজিনাল ইনডেক্স একটি Map এ স্টোর করব।
 * ২. `std::map` C++ এ বাইনারি সার্চ ট্রি (Red-Black Tree) হিসেবে ইমপ্লিমেন্ট করা, তাই এটি স্বয়ংক্রিয়ভাবে Key (`start` পয়েন্ট) অনুযায়ী সর্ট হয়ে থাকবে।
 * ৩. এরপর প্রতিটি ইন্টারভালের `end` এর জন্য, আমরা Map এ বাইনারি সার্চ (`lower_bound`) চালাব।
 *    `lower_bound(end)` আমাদের সেই প্রথম `start` পয়েন্টটি দেবে যা `end` এর চেয়ে বড় বা সমান।
 * ৪. যদি পাওয়া যায়, তবে তার অরিজিনাল ইনডেক্সটি রেজাল্টে রাখব। না পাওয়া গেলে -1।
 * 
 * Time Complexity: O(N log N) - Map এ ইনসার্ট এবং lower_bound সার্চের জন্য।
 * Space Complexity: O(N) - Map এর জন্য।
 */