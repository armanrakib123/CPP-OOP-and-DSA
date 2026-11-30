#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    bool canAttendMeetings(vector<vector<int>>& intervals) {
        if (intervals.empty()) return true;
        
        // Start time অনুযায়ী সর্ট
        sort(intervals.begin(), intervals.end());
        
        // ওভারল্যাপ চেক
        for (int i = 1; i < intervals.size(); i++) {
            int prev_end = intervals[i - 1][1];
            int current_start = intervals[i][0];
            
            if (current_start < prev_end) {
                return false; // ওভারল্যাপ!
            }
        }
        
        return true;
    }
};

int main() {
    vector<vector<int>> intervals1 = {{0, 30}, {5, 10}, {15, 20}};
    vector<vector<int>> intervals2 = {{7, 10}, {2, 4}};
    
    Solution sol;
    cout << "Can attend all (1)? " << (sol.canAttendMeetings(intervals1) ? "Yes" : "No") << endl; // Output: No
    cout << "Can attend all (2)? " << (sol.canAttendMeetings(intervals2) ? "Yes" : "No") << endl; // Output: Yes
    
    return 0;
}

























/*
 * Problem: 252. Meeting Rooms (LeetCode Easy - Premium) - **FAANG Interval Base**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু মিটিংয়ের সময় `[start, end]` দেওয়া আছে। 
 * একজন মানুষ কি সবগুলো মিটিং এটেন্ড করতে পারবে? 
 * অর্থাৎ, কোনো দুটি মিটিং কি ওভারল্যাপ (overlap) করে কিনা তা চেক করতে হবে।
 * 
 * Optimal Approach (Sorting Intervals):
 * ১. প্রথমে মিটিংগুলোকে তাদের `start` সময় অনুযায়ী ছোট থেকে বড় সর্ট করব।
 * ২. এরপর লুপ চালিয়ে দেখব কোনো মিটিংয়ের `start` সময় কি ঠিক আগের মিটিংয়ের `end` সময়ের আগে শুরু হয়েছে কিনা।
 * ৩. যদি `current_start < prev_end` হয়, তার মানে মিটিং ওভারল্যাপ করেছে। (রিটার্ন False)।
 * ৪. লুপ শেষ হলে, কোনো ওভারল্যাপ নেই (রিটার্ন True)।
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(1)
 */