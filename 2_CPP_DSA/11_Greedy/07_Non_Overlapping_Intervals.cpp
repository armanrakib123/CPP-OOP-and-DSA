#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        if (intervals.empty()) return 0;
        
        // End time অনুযায়ী সর্ট করা
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1]; 
        });
        
        int count = 0; // কয়টি মুছতে হবে
        int prevEnd = intervals[0][1];
        
        for (int i = 1; i < intervals.size(); i++) {
            // যদি ওভারল্যাপ করে (নতুনটার শুরু যদি আগেরটার শেষের আগে হয়)
            if (intervals[i][0] < prevEnd) {
                count++; // একটি মুছে ফেলতে হবে
            } else {
                // ওভারল্যাপ না করলে নতুনটার end সময় আপডেট করা
                prevEnd = intervals[i][1];
            }
        }
        
        return count;
    }
};

int main() {
    vector<vector<int>> intervals = {{1, 2}, {2, 3}, {3, 4}, {1, 3}};
    
    Solution sol;
    cout << "Min removals to make non-overlapping: " << sol.eraseOverlapIntervals(intervals) << endl; 
    // Output: 1 (মুছে ফেলতে হবে {1,3})
    
    return 0;
}

















/*
 * Problem: 435. Non-overlapping Intervals (LeetCode Medium) - **FAANG Interval Scheduling**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু ইন্টারভাল `[start, end]` দেওয়া আছে। 
 * কিছু ইন্টারভাল হয়তো একে অপরের উপর ওভারল্যাপ (overlap) করে।
 * সবগুলো ইন্টারভালকে নন-ওভারল্যাপিং করতে হলে সর্বনিম্ন কয়টি ইন্টারভাল মুছে ফেলতে (remove) হবে?
 * 
 * Optimal Approach (Greedy - Sort by End Time):
 * এটি ক্লাসিক "Activity Selection Problem" বা "Interval Scheduling" এর মতো।
 * ১. আমরা চাই বেশি থেকে বেশি ইন্টারভাল রাখতে (যাতে ডিলিট কম করতে হয়)।
 * ২. বেশি ইন্টারভাল রাখতে হলে, যে ইন্টারভালটি **আগে শেষ হয় (Early end time)**, তাকে আগে জায়গা দিতে হবে। 
 *    কারণ সে আগে শেষ হলে অন্য ইন্টারভালগুলোর জন্য জায়গা খালি থাকবে।
 * ৩. তাই আমরা ইন্টারভালগুলোকে তাদের `end time` অনুযায়ী সর্ট করব।
 * ৪. একটি ভ্যারিয়েবল `prevEnd` রাখব যা শেষ নেওয়া ইন্টারভালের শেষ প্রান্ত ট্র্যাক করবে।
 * ৫. যদি নতুন ইন্টারভালের `start` < `prevEnd` হয়, তবে তারা ওভারল্যাপ করেছে। আমাদের একটি মুছতে হবে (`count++`)। 
 *    (সর্ট করা থাকার কারণে আমরা অটোমেটিক্যালি যেটার `end` বড় সেটাকে মুছে ফেলছি)।
 * ৬. ওভারল্যাপ না করলে `prevEnd` আপডেট করে নতুনটার `end` রাখব।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(1) (বা O(log N) সর্টিং এর উপর ভিত্তি করে)।
 */