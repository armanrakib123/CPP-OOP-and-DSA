#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int furthestBuilding(vector<int>& heights, int bricks, int ladders) {
        priority_queue<int, vector<int>, greater<int>> minHeap;
        
        for (int i = 0; i < heights.size() - 1; i++) {
            int diff = heights[i + 1] - heights[i];
            
            // যদি পরের বিল্ডিং বড় হয়
            if (diff > 0) {
                minHeap.push(diff);
                
                // যদি মইয়ের সংখ্যার চেয়ে বেশি লাফ দিয়ে ফেলি
                if (minHeap.size() > ladders) {
                    // সবচেয়ে ছোট লাফটির জন্য ইট ব্যবহার করব
                    bricks -= minHeap.top();
                    minHeap.pop();
                }
                
                // যদি ইট শেষ হয়ে যায়, তাহলে i পর্যন্তই আসা যাবে
                if (bricks < 0) {
                    return i;
                }
            }
        }
        
        // যদি সবগুলো বিল্ডিং পার হওয়া যায়
        return heights.size() - 1;
    }
};

int main() {
    vector<int> heights = {4, 2, 7, 6, 9, 14, 12};
    int bricks = 5, ladders = 1;
    
    Solution sol;
    cout << "Furthest Building: " << sol.furthestBuilding(heights, bricks, ladders) << endl; 
    // Output: 4 (Index 4 is height 9)
    // 4->2 (0), 2->7 (diff 5, use ladder), 7->6 (0), 6->9 (diff 3, use 3 bricks). Remaining bricks 2, next diff 5 -> Can't go.
    
    return 0;
}






















/*
 * Problem: 1642. Furthest Building You Can Reach (LeetCode Medium) - **FAANG Very Important**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু বিল্ডিংয়ের উচ্চতা দেওয়া আছে। আমাদের কাছে নির্দিষ্ট সংখ্যক ইট (bricks) এবং মই (ladders) আছে।
 * বর্তমান বিল্ডিং থেকে পরের বিল্ডিংয়ে যেতে হলে:
 * - যদি পরের বিল্ডিং ছোট বা সমান হয়, কোনো কিছু লাগবে না।
 * - যদি পরের বিল্ডিং বড় হয়, তবে আমাদের (উচ্চতার পার্থক্য) সংখ্যক ইট অথবা ১টি মই ব্যবহার করতে হবে।
 * আমাদের বের করতে হবে সর্বোচ্চ কততম বিল্ডিংয়ে পৌঁছানো সম্ভব।
 * 
 * Optimal Approach (Min-Heap / Greedy):
 * মই (ladders) সবচেয়ে বড় লাফগুলোর জন্য ব্যবহার করা বুদ্ধিমানের কাজ। 
 * ১. আমরা এগিয়ে যেতে থাকব এবং প্রতিটি পজিটিভ পার্থক্য (লাফ) একটি Min-Heap এ জমা করব।
 * ২. আমরা ধরে নেব যে এই লাফগুলোর জন্য আমরা মই ব্যবহার করছি।
 * ৩. যদি হিপের সাইজ আমাদের মোট মইয়ের সংখ্যার (ladders) চেয়ে বেশি হয়ে যায়, 
 *    তার মানে আমরা সবচেয়ে ছোট লাফটির জন্য মই ব্যবহার না করে ইট (bricks) ব্যবহার করব।
 * ৪. হিপ থেকে সবচেয়ে ছোট লাফটি পপ করে ইটের সংখ্যা থেকে বিয়োগ করব।
 * ৫. যদি ইটের সংখ্যা 0 এর নিচে চলে যায়, তার মানে আমরা আর এগোতে পারব না। বর্তমান বিল্ডিংয়ের ইনডেক্সই হবে উত্তর।
 * 
 * Time Complexity: O(N log L) - যেখানে L হলো মইয়ের সংখ্যা (হিপের সর্বোচ্চ সাইজ)।
 * Space Complexity: O(L) - Min-Heap এর জন্য।
 */