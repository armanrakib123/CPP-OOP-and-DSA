#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;


class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        if (intervals.empty()) return 0;
        
        // Start time অনুযায়ী সর্ট
        sort(intervals.begin(), intervals.end());
        
        // Min-Heap (Track end times of ongoing meetings)
        priority_queue<int, vector<int>, greater<int>> minHeap;
        
        // প্রথম মিটিং হিপে পুশ করা
        minHeap.push(intervals[0][1]);
        
        for (int i = 1; i < intervals.size(); i++) {
            // যদি সবচেয়ে আগে শেষ হওয়া মিটিংটি, নতুন মিটিং শুরুর আগেই শেষ হয়ে যায়
            if (minHeap.top() <= intervals[i][0]) {
                minHeap.pop(); // রুম খালি হলো
            }
            
            // নতুন মিটিং রুমে ঢুকল (তার end time হিপে পুশ)
            minHeap.push(intervals[i][1]);
        }
        
        // হিপের সাইজই হলো মোট কয়টি রুম অ্যাটিভ আছে
        return minHeap.size();
    }
};

int main() {
    vector<vector<int>> intervals = {{0, 30}, {5, 10}, {15, 20}};
    
    Solution sol;
    cout << "Minimum meeting rooms: " << sol.minMeetingRooms(intervals) << endl; 
    // Output: 2 (Room 1: [0,30]. Room 2: [5,10] then [15,20])
    
    return 0;
}


























/*
 * Problem: 253. Meeting Rooms II (LeetCode Medium - Premium) - **FAANG Priority Queue / Sweep Line**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু মিটিংয়ের সময় `[start, end]` দেওয়া আছে। 
 * সবগুলো মিটিং পরিচালনা করতে সর্বনিম্ন কয়টি মিটিং রুম লাগবে?
 * 
 * Optimal Approach 1 (Min-Heap):
 * ১. মিটিংগুলোকে `start` সময় অনুযায়ী সর্ট করব।
 * ২. একটি Min-Heap রাখব যা বর্তমানে চলছে এমন মিটিংগুলোর `end` সময় ট্র্যাক করবে।
 * ৩. নতুন মিটিং শুরু হওয়ার সময় চেক করব: হিপের টপ (যে মিটিং সবচেয়ে আগে শেষ হবে) এর `end` সময় 
 *    কি নতুন মিটিংয়ের `start` সময়ের চেয়ে ছোট বা সমান?
 * ৪. যদি হ্যাঁ, তবে আগের মিটিংটি শেষ হয়ে গেছে এবং আমরা ওই রুমটি নতুন মিটিংয়ের জন্য ব্যবহার করতে পারি। 
 *    তাই হিপ থেকে সেটি বের (pop) করে দেব।
 * ৫. এরপর নতুন মিটিংয়ের `end` সময় হিপে পুশ করব (রুম দখল হলো)।
 * ৬. হিপের সাইজই হবে প্রয়োজনীয় মিটিং রুমের সংখ্যা।
 * 
 * Optimal Approach 2 (Chronological Ordering / Sweep Line):
 * ১. `start_times` এবং `end_times` দুটি আলাদা অ্যারে বানিয়ে সর্ট করব।
 * ২. দুটি পয়েন্টার `s_ptr` এবং `e_ptr` নিয়ে লুপ চালাব।
 * ৩. যদি একটি মিটিং শুরু হয় (`start[s_ptr] < end[e_ptr]`), তবে রুম বাড়াব।
 * ৪. যদি মিটিং শেষ হয়, তবে রুম কমাব এবং `e_ptr++`।
 * 
 * (নিচে Min-Heap Approach ইমপ্লিমেন্ট করা হলো যা ইন্টারভিউতে বেশি পছন্দ করা হয়)
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */