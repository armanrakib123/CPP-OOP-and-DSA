#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n = matrix.size();
        // Min-Heap: {value, {row, col}}
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> minHeap;
        
        // প্রতিটি রো এর প্রথম এলিমেন্ট পুশ করা (সর্বোচ্চ N বা K টি)
        for (int i = 0; i < min(n, k); i++) {
            minHeap.push({matrix[i][0], {i, 0}});
        }
        
        int result = 0;
        
        // K বার পপ করা
        for (int i = 0; i < k; i++) {
            auto curr = minHeap.top();
            minHeap.pop();
            
            result = curr.first;
            int r = curr.second.first;
            int c = curr.second.second;
            
            // যদি ডানদিকে আরও এলিমেন্ট থাকে, তবে সেটি হিপে দেওয়া
            if (c + 1 < n) {
                minHeap.push({matrix[r][c + 1], {r, c + 1}});
            }
        }
        
        return result;
    }
};

int main() {
    vector<vector<int>> matrix = {
        {1, 5, 9},
        {10, 11, 13},
        {12, 13, 15}
    };
    int k = 8;
    
    Solution sol;
    cout << "Kth Smallest Element is: " << sol.kthSmallest(matrix, k) << endl; 
    // Output: 13
    
    return 0;
}






















/*
 * Problem: 378. Kth Smallest Element in a Sorted Matrix (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি N x N ম্যাট্রিক্স দেওয়া আছে যেখানে প্রতিটি রো (Row) এবং কলাম (Column) ছোট থেকে বড় সাজানো আছে।
 * আমাদের ম্যাট্রিক্সের K-তম সবচেয়ে ছোট উপাদানটি খুঁজে বের করতে হবে।
 * 
 * Optimal Approach (Min-Heap):
 * এটি `Merge K Sorted Lists` এর মতোই কাজ করে।
 * ১. প্রথমে প্রতিটি রো-এর প্রথম উপাদানটি (সবচেয়ে ছোট) একটি Min-Heap এ পুশ করব। 
 *    হিপে আমরা রাখব: `{value, {row_idx, col_idx}}`
 * ২. এরপর K বার হিপ থেকে টপ এলিমেন্ট (সবচেয়ে ছোট) পপ করব। 
 * ৩. প্রতিবার পপ করার পর, যে এলিমেন্টটি পপ করলাম তার ঠিক ডানদিকের এলিমেন্টটি (একই রো-এর পরবর্তী কলাম) হিপে পুশ করব (যদি থাকে)।
 * ৪. K-তম পপ করা এলিমেন্টটিই হবে উত্তর।
 * 
 * Binary Search পদ্ধতি দিয়ে এটি আরও অপ্টিমাইজ (O(N log(Max-Min))) করা যায়, তবে হিপ মডিউলের জন্য এই পদ্ধতিটি বেশি প্রাসঙ্গিক।
 * 
 * Time Complexity: O(K log N) - প্রথম কলাম ইনসার্ট করতে O(N), তারপর K বার পপ/পুশ করতে O(K log N)।
 * Space Complexity: O(N) - হিপে সর্বোচ্চ N টি এলিমেন্ট থাকবে।
 */