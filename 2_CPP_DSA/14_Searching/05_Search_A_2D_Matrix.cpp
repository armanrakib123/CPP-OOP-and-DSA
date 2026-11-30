#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        if (matrix.empty() || matrix[0].empty()) return false;
        
        int m = matrix.size();
        int n = matrix[0].size();
        
        int left = 0;
        int right = m * n - 1;
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            
            int mid_val = matrix[mid / n][mid % n];
            
            if (mid_val == target) {
                return true;
            } else if (mid_val < target) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        
        return false;
    }
};

int main() {
    vector<vector<int>> matrix = {
        {1, 3, 5, 7},
        {10, 11, 16, 20},
        {23, 30, 34, 60}
    };
    int target = 3;
    
    Solution sol;
    cout << "Is " << target << " present? " << (sol.searchMatrix(matrix, target) ? "Yes" : "No") << endl; 
    
    return 0;
}






















/*
 * Problem: 74. Search a 2D Matrix (LeetCode Medium) - **FAANG Matrix Binary Search**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি 2D ম্যাট্রিক্স দেওয়া আছে যার বৈশিষ্ট্য হলো:
 * ১. প্রতিটি রো (row) বাম থেকে ডানে সর্টেড।
 * ২. প্রতিটি রো এর প্রথম উপাদানটি ঠিক আগের রো এর শেষ উপাদানের চেয়ে বড়।
 * অর্থাৎ, পুরো ম্যাট্রিক্সটিকে যদি আমরা পাশাপাশি খুলে (flatten) ফেলি, তবে এটি একটি পুরোপুরি সর্টেড 1D অ্যারে হয়ে যাবে!
 * 
 * Optimal Approach (Treating 2D as 1D):
 * ১. ম্যাট্রিক্সের ডাইমেনশন `m x n`। মোট উপাদান `m * n`।
 * ২. আমরা এটিকে একটি 1D অ্যারে হিসেবে চিন্তা করে বাইনারি সার্চ চালাব। `left = 0`, `right = m * n - 1`।
 * ৩. `mid` বের করার পর, সেটিকে 2D ইনডেক্সে কনভার্ট করতে হবে:
 *    - `row = mid / n`
 *    - `col = mid % n`
 * ৪. এরপর সাধারণ বাইনারি সার্চের লজিক: `matrix[row][col]` কে `target` এর সাথে তুলনা করা।
 * 
 * Time Complexity: O(log(M * N))
 * Space Complexity: O(1)
 */