#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


class Solution {
public:
    double mincostToHireWorkers(vector<int>& quality, vector<int>& wage, int k) {
        int n = quality.size();
        vector<pair<double, int>> workers; // {ratio, quality}
        
        for (int i = 0; i < n; i++) {
            workers.push_back({(double)wage[i] / quality[i], quality[i]});
        }
        
        // Ratio অনুযায়ী সাজানো
        sort(workers.begin(), workers.end());
        
        priority_queue<int> maxHeap; // কোয়ালিটি স্টোর করবে
        double minCost = 1e15; // অনেক বড় একটি মান
        int totalQuality = 0;
        
        for (auto& worker : workers) {
            double ratio = worker.first;
            int q = worker.second;
            
            totalQuality += q;
            maxHeap.push(q);
            
            // যদি K জনের বেশি হয়, তবে সবচেয়ে বেশি কোয়ালিটিওয়ালাকে বাদ দেব
            if (maxHeap.size() > k) {
                totalQuality -= maxHeap.top();
                maxHeap.pop();
            }
            
            // যদি ঠিক K জন হয়, তবে Cost হিসাব করব
            if (maxHeap.size() == k) {
                minCost = min(minCost, totalQuality * ratio);
            }
        }
        
        return minCost;
    }
};

int main() {
    vector<int> quality = {10, 20, 5};
    vector<int> wage = {70, 50, 30};
    int k = 2;
    
    Solution sol;
    cout << "Min Cost: " << sol.mincostToHireWorkers(quality, wage, k) << endl; 
    // Output: 105.00000
    
    return 0;
}
























/*
 * Problem: 857. Minimum Cost to Hire K Workers (LeetCode Hard) - **FAANG Hard**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের N জন র্কার আছে। প্রত্যেকের একটি কোয়ালিটি (quality) এবং একটি মিনিমাম মজুরি (wage) দেওয়া আছে।
 * আমাদের K জন র্কার নিয়োগ দিতে হবে এমনভাবে যেন:
 * ১. প্রত্যেকে তার কোয়ালিটির অনুপাতে (proportional) মজুরি পায়।
 * ২. প্রত্যেকে তার মিনিমাম মজুরির সমান বা বেশি মজুরি পায়।
 * ৩. মোট মজুরির খরচ (total cost) সর্বনিম্ন হয়।
 * 
 * Optimal Approach (Sorting + Max-Heap):
 * - মজুরির অনুপাত (Ratio) = Wage / Quality।
 * - যদি আমরা K জন র্কার নিই, তবে তাদের সবাইকে গ্রুপে থাকা সর্বোচ্চ Ratio অনুযায়ী মজুরি দিতে হবে (নয়তো কেউ তার মিনিমাম মজুরি পাবে না)।
 * - Cost = (Group এর মোট Quality) * (Group এর সর্বোচ্চ Ratio)।
 * 
 * ১. আমরা র্কারদের তাদের Ratio (Wage/Quality) অনুযায়ী ছোট থেকে বড় সাজাব (Sort)।
 * ২. একটি Max-Heap ব্যবহার করে K জনের একটি গ্রুপ মেইনটেইন করব এবং তাদের মোট কোয়ালিটি (totalQuality) ট্র্যাক করব।
 * ৩. যেহেতু আমরা Ratio অনুযায়ী সর্ট করে এগোচ্ছি, বর্তমান র্কারের Ratio-ই হবে গ্রুপের সর্বোচ্চ Ratio।
 * ৪. যখনই হিপের সাইজ K এর বেশি হবে, আমরা সবচেয়ে বেশি কোয়ালিটির র্কারকে বাদ দেব (কারণ আমরা Cost কমাতে চাই, Cost = totalQuality * Ratio)।
 * ৫. প্রতি ধাপে Cost হিসাব করে সর্বনিম্নটি সেভ করব।
 * 
 * Time Complexity: O(N log N) - Sorting এর জন্য। হিপ অপারেশন O(N log K)।
 * Space Complexity: O(N + K) - Pair vector এবং Heap এর জন্য।
 */