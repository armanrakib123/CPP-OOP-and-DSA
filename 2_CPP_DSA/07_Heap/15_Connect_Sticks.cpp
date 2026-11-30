#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int connectSticks(vector<int>& sticks) {
        priority_queue<int, vector<int>, greater<int>> minHeap(sticks.begin(), sticks.end());
        int totalCost = 0;
        
        while (minHeap.size() > 1) {
            // সবচেয়ে ছোট দুটি লাঠি নেওয়া
            int stick1 = minHeap.top();
            minHeap.pop();
            
            int stick2 = minHeap.top();
            minHeap.pop();
            
            // তাদের জোড়া লাগানোর খরচ
            int cost = stick1 + stick2;
            totalCost += cost;
            
            // নতুন লাঠিটি আবার হিপে রাখা
            minHeap.push(cost);
        }
        
        return totalCost;
    }
};

int main() {
    vector<int> sticks = {2, 4, 3};
    Solution sol;
    cout << "Min Cost to Connect Sticks: " << sol.connectSticks(sticks) << endl; 
    // Output: 14 (প্রথমে 2+3=5 খরচ, লাঠি হলো [4,5]। তারপর 4+5=9 খরচ। মোট খরচ = 5+9=14)
    
    return 0;
}
























/*
 * Problem: 1167. Minimum Cost to Connect Sticks (LeetCode Medium) / Min Cost to Connect Ropes
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের কাছে বেশ কয়েকটি লাঠি (বা দড়ি) আছে যাদের দৈর্ঘ্য দেওয়া আছে। 
 * যেকোনো দুটি লাঠি জোড়া লাগাতে তাদের দৈর্ঘ্যের যোগফলের সমান খরচ হয়।
 * আমাদের সব লাঠি জোড়া লাগিয়ে একটি বড় লাঠি বানাতে হবে, যেন মোট খরচ সর্বনিম্ন হয়।
 * 
 * Optimal Approach (Greedy + Min-Heap):
 * যেহেতু প্রতিবার জোড়া লাগানোর পর নতুন লাঠিটির দৈর্ঘ্য পরের বারও খরচে যোগ হবে, 
 * তাই আমরা সবসময় চাইব সবচেয়ে ছোট দুটি লাঠি আগে জোড়া লাগাতে। 
 * 
 * ১. একটি Min-Heap এ সব লাঠির দৈর্ঘ্য পুশ করব।
 * ২. যতক্ষণ হিপে ১টির বেশি লাঠি থাকবে:
 *    - হিপ থেকে সবচেয়ে ছোট দুটি লাঠি পপ করব।
 *    - তাদের জোড়া লাগানোর খরচ (sum) মোট খরচে (totalCost) যোগ করব।
 *    - নতুন জোড়া লাগানো লাঠিটি (sum) আবার হিপে পুশ করব।
 * ৩. হিপে ১টি লাঠি অবশিষ্ট থাকলে লুপ থামিয়ে মোট খরচ রিটার্ন করব।
 * 
 * Time Complexity: O(N log N) - প্রতিটি হিপ ইনসার্ট ও ডিলিটের জন্য।
 * Space Complexity: O(N) - হিপের জন্য।
 */