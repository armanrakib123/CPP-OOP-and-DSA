#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        if (matrix.empty() || matrix[0].empty()) return false;
        
        int m = matrix.size();
        int n = matrix[0].size();
        
        int row = 0;
        int col = n - 1;
        
        while (row < m && col >= 0) {
            if (matrix[row][col] == target) {
                return true;
            } 
            else if (matrix[row][col] > target) {
                col--;
            } 
            else {
                row++;
            }
        }
        
        return false;
    }
};

int main() {
    vector<vector<int>> matrix = {
        {1,   4,  7, 11, 15},
        {2,   5,  8, 12, 19},
        {3,   6,  9, 16, 22},
        {10, 13, 14, 17, 24},
        {18, 21, 23, 26, 30}
    };
    int target = 5;
    
    Solution sol;
    cout << "Is " << target << " present? " << (sol.searchMatrix(matrix, target) ? "Yes" : "No") << endl; 
    
    return 0;
}

























/*
 * Problem: 240. Search a 2D Matrix II (LeetCode Medium) - **FAANG Staircase Search**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এই 2D ম্যাট্রিক্সের বৈশিষ্ট্য হলো:
 * ১. প্রতিটি রো বাম থেকে ডানে সর্টেড।
 * ২. প্রতিটি কলাম উপর থেকে নিচে সর্টেড।
 * আগের ম্যাট্রিক্সের মতো এটি 1D তে পুরোপুরি সর্টেড নয়। 
 * 
 * Optimal Approach (Staircase Search / Top-Right Pointer):
 * ১. আমরা টপ-রাইট কর্নার (Top-Right corner) থেকে শুরু করব: `row = 0`, `col = n - 1`।
 * ২. কেন? কারণ এই পজিশনে একটি সুন্দর প্রপার্টি আছে: 
 *    এর বাম দিকের সব উপাদান এর চেয়ে ছোট, এবং নিচের দিকের সব উপাদান এর চেয়ে বড়।
 * ৩. যদি `matrix[row][col] == target` হয়, পেয়ে গেছি (Return true)।
 * ৪. যদি `matrix[row][col] > target` হয়, তার মানে টার্গেটটি ছোট, তাই আমাদের বামে যেতে হবে (`col--`)।
 * ৫. যদি `matrix[row][col] < target` হয়, তার মানে টার্গেটটি বড়, তাই আমাদের নিচে যেতে হবে (`row++`)।
 * 
 * Time Complexity: O(M + N) - আমরা সর্বোচ্চ একটি রো এবং একটি কলাম ট্রাভার্স করব।
 * Space Complexity: O(1)
 */