#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;


class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        if (intervals.empty()) return 0;
        
        // শুরুর সময় অনুযায়ী সাজানো
        sort(intervals.begin(), intervals.end());
        
        // Min-Heap টু স্টোর end times
        priority_queue<int, vector<int>, greater<int>> minHeap;
        
        // প্রথম মিটিংয়ের শেষ সময় হিপে ঢোকানো
        minHeap.push(intervals[0][1]);
        
        for (int i = 1; i < intervals.size(); i++) {
            // যদি একটি রুম খালি হয়ে যায় (আগের মিটিং শেষ)
            if (minHeap.top() <= intervals[i][0]) {
                minHeap.pop(); // রুমটি খালি করা হলো
            }
            // বর্তমান মিটিংয়ের শেষ সময় হিপে (রুম বরাদ্দ করা হলো)
            minHeap.push(intervals[i][1]);
        }
        
        // হিপে যতগুলো মিটিং থাকবে (রুম), সেটাই উত্তর
        return minHeap.size();
    }
};

int main() {
    vector<vector<int>> intervals = {{0, 30}, {5, 10}, {15, 20}};
    Solution sol;
    cout << "Minimum Meeting Rooms: " << sol.minMeetingRooms(intervals) << endl; 
    // Output: 2 
    // (Room 1: [0,30], Room 2: [5,10] -> [15,20])
    
    return 0;
}























/*
 * Problem: 253. Meeting Rooms II (LeetCode Medium) / Merge Intervals with Heap 
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বেশ কয়েকটি মিটিংয়ের শুরুর সময় (start) এবং শেষ সময় (end) দেওয়া আছে। 
 * একই সময়ে চলা (overlapping) মিটিংগুলোর জন্য আলাদা রুম লাগবে। 
 * আমাদের বের করতে হবে সর্বনিম্ন কয়টি মিটিং রুম লাগবে।
 * 
 * Optimal Approach (Sorting + Min-Heap):
 * ১. প্রথমে মিটিংগুলোকে তাদের শুরুর সময় (start time) অনুযায়ী ছোট থেকে বড় সাজাব।
 * ২. একটি Min-Heap ব্যবহার করব যেখানে আমরা বর্তমানে চলা মিটিংগুলোর শেষ সময় (end time) রাখব।
 * ৩. প্রতিটি মিটিংয়ের জন্য চেক করব: 
 *    - যদি হিপের সবচেয়ে ছোট শেষ সময় (টপ এলিমেন্ট) বর্তমান মিটিংয়ের শুরুর সময়ের চেয়ে ছোট বা সমান হয়, 
 *      তার মানে একটি রুম খালি হয়ে গেছে! আমরা হিপ থেকে সেটি পপ করে বর্তমান মিটিংটি সেখানে ঢোকাতে পারি।
 *    - আর যদি খালি না হয় (overlap করে), তবে নতুন রুম লাগবে।
 * ৪. হিপে বর্তমান মিটিংয়ের শেষ সময়টি পুশ করব।
 * ৫. সবশেষে হিপের সাইজই হবে প্রয়োজনীয় মিটিং রুমের সংখ্যা।
 * 
 * Time Complexity: O(N log N) - Sorting এবং Heap অপারেশনের জন্য।
 * Space Complexity: O(N) - হিপের জন্য।
 */