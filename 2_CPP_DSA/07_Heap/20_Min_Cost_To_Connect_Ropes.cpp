#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    long long minCost(vector<long long>& arr) {
        priority_queue<long long, vector<long long>, greater<long long>> minHeap(arr.begin(), arr.end());
        long long totalCost = 0;
        
        while (minHeap.size() > 1) {
            // সবচেয়ে ছোট দুটি দড়ি নেওয়া
            long long rope1 = minHeap.top();
            minHeap.pop();
            
            long long rope2 = minHeap.top();
            minHeap.pop();
            
            // তাদের জোড়া লাগানোর খরচ
            long long cost = rope1 + rope2;
            totalCost += cost;
            
            // নতুন দড়িটি আবার হিপে রাখা
            minHeap.push(cost);
        }
        
        return totalCost;
    }
};

int main() {
    vector<long long> arr = {4, 3, 2, 6};
    Solution sol;
    cout << "Min Cost to Connect Ropes: " << sol.minCost(arr) << endl; 
    // Output: 29
    // 2+3=5 (cost 5), ropes: 4, 5, 6
    // 4+5=9 (cost 9), ropes: 6, 9
    // 6+9=15 (cost 15). Total cost = 5 + 9 + 15 = 29
    
    return 0;
}























/*
 * Problem: Minimum Cost to Connect Ropes (Similar to Connect Sticks)
 * 
 * Note: এটি "15_Connect_Sticks.cpp" এর হুবহু একটি কপি, যা GeeksforGeeks এবং অন্যান্য প্ল্যাটফর্মে "Min Cost to Connect Ropes" নামে খুবই জনপ্রিয়।
 * রিপোজিটরি কভার করার জন্য এটি আলাদা ফাইলে দেওয়া হলো।
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের কাছে বেশ কয়েকটি দড়ি (ropes) আছে যাদের দৈর্ঘ্য দেওয়া আছে। 
 * যেকোনো দুটি দড়ি জোড়া লাগাতে তাদের দৈর্ঘ্যের যোগফলের সমান খরচ হয়।
 * আমাদের সব দড়ি জোড়া লাগিয়ে একটি বড় দড়ি বানাতে হবে, যেন মোট খরচ সর্বনিম্ন হয়।
 * 
 * Optimal Approach (Greedy + Min-Heap):
 * যেহেতু প্রতিবার জোড়া লাগানোর পর নতুন দড়িটির দৈর্ঘ্য পরের বারও খরচে যোগ হবে, 
 * তাই আমরা সবসময় চাইব সবচেয়ে ছোট দুটি দড়ি আগে জোড়া লাগাতে। 
 * 
 * ১. একটি Min-Heap এ সব দড়ির দৈর্ঘ্য পুশ করব।
 * ২. যতক্ষণ হিপে ১টির বেশি দড়ি থাকবে:
 *    - হিপ থেকে সবচেয়ে ছোট দুটি দড়ি পপ করব।
 *    - তাদের জোড়া লাগানোর খরচ (sum) মোট খরচে (totalCost) যোগ করব।
 *    - নতুন জোড়া লাগানো দড়িটি (sum) আবার হিপে পুশ করব।
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */