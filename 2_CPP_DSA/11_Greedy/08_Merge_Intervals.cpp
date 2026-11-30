#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        if (intervals.empty()) return {};
        
        // Start time অনুযায়ী সর্ট করা
        sort(intervals.begin(), intervals.end());
        
        vector<vector<int>> result;
        result.push_back(intervals[0]);
        
        for (int i = 1; i < intervals.size(); i++) {
            // result এর শেষ ইন্টারভালটি নেওয়া
            vector<int>& last_merged = result.back();
            
            // যদি ওভারল্যাপ করে (বর্তমানের start <= আগেরটির end)
            if (intervals[i][0] <= last_merged[1]) {
                // End কে ম্যাক্সিমাম দিয়ে আপডেট করা
                last_merged[1] = max(last_merged[1], intervals[i][1]);
            } else {
                // ওভারল্যাপ না করলে সরাসরি যোগ করা
                result.push_back(intervals[i]);
            }
        }
        
        return result;
    }
};

int main() {
    vector<vector<int>> intervals = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    
    Solution sol;
    vector<vector<int>> res = sol.merge(intervals);
    
    cout << "Merged Intervals:\n";
    for (auto& iv : res) {
        cout << "[" << iv[0] << ", " << iv[1] << "] ";
    }
    cout << endl;
    // Output: [1, 6] [8, 10] [15, 18]
    
    return 0;
}




















/*
 * Problem: 56. Merge Intervals (LeetCode Medium) - **FAANG Array Masterpiece**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু ইন্টারভাল দেওয়া আছে। যদি দুটি ইন্টারভাল ওভারল্যাপ করে, তবে তাদেরকে মার্জ (merge) করে একটি বড় ইন্টারভাল বানাতে হবে।
 * 
 * Optimal Approach (Sort by Start Time):
 * ১. প্রথমে আমরা ইন্টারভালগুলোকে তাদের `start time` অনুযায়ী সর্ট করব। 
 *    (এর ফলে ওভারল্যাপ করা ইন্টারভালগুলো পাশাপাশি চলে আসবে)।
 * ২. প্রথম ইন্টারভালটি `result` এ পুশ করব। 
 * ৩. এরপর লুপ চালিয়ে দেখব: 
 *    বর্তমান ইন্টারভালের `start` যদি `result` এর শেষ ইন্টারভালের `end` এর সমান বা ছোট হয়, 
 *    তার মানে তারা ওভারল্যাপ করছে। 
 * ৪. ওভারল্যাপ করলে, আমরা `result` এর শেষ ইন্টারভালের `end` কে আপডেট করে দেব `max(আগের end, বর্তমান end)` দিয়ে।
 * ৫. যদি ওভারল্যাপ না করে, তবে বর্তমান ইন্টারভালটি সরাসরি `result` এ পুশ করব।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(N) - আউটপুট রেজাল্ট স্টোর করার জন্য।
 */