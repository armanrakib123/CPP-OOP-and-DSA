#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();
        
        bool firstRowZero = false;
        bool firstColZero = false;
        
        // Step 1: প্রথম সারি এবং প্রথম কলামে 0 আছে কি না চেক করি
        for (int i = 0; i < m; i++) {
            if (matrix[i][0] == 0) firstColZero = true;
        }
        for (int j = 0; j < n; j++) {
            if (matrix[0][j] == 0) firstRowZero = true;
        }
        
        // Step 2: বাকি ম্যাট্রিক্স চেক করি এবং প্রথম সারি/কলামকে ফ্ল্যাগ হিসেবে মার্ক করি
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (matrix[i][j] == 0) {
                    matrix[i][0] = 0; // Row mark
                    matrix[0][j] = 0; // Col mark
                }
            }
        }
        
        // Step 3: মার্ক করা ফ্ল্যাগ অনুযায়ী ম্যাট্রিক্সের ভেতরের অংশ 0 করি
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (matrix[i][0] == 0 || matrix[0][j] == 0) {
                    matrix[i][j] = 0;
                }
            }
        }
        
        // Step 4: যদি প্রথম কলাম বা সারি 0 করতে হয়, তবে তা করি
        if (firstColZero) {
            for (int i = 0; i < m; i++) matrix[i][0] = 0;
        }
        if (firstRowZero) {
            for (int j = 0; j < n; j++) matrix[0][j] = 0;
        }
    }
};

int main() {
    Solution sol;
    vector<vector<int>> matrix = {
        {1, 1, 1},
        {1, 0, 1},
        {1, 1, 1}
    };
    
    sol.setZeroes(matrix);
    
    cout << "Matrix after Set Zeroes:" << endl;
    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix[0].size(); j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    // Output:
    // 1 0 1
    // 0 0 0
    // 1 0 1
    
    return 0;
}





















/*
 * Problem: 73. Set Matrix Zeroes (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি m x n ম্যাট্রিক্স দেওয়া আছে। যদি কোনো উপাদান 0 হয়, তবে সেই সারি (row) এবং কলাম (column) এর সব উপাদান 0 করে দিতে হবে।
 * শর্ত: In-place করতে হবে এবং O(1) Space Complexity তে করতে হবে।
 * 
 * Optimal Approach (In-place Array Marking):
 * আমরা ম্যাট্রিক্সের প্রথম সারি এবং প্রথম কলামকে ফ্ল্যাগ (flag) হিসেবে ব্যবহার করব যে কোন সারি বা কলামটি 0 করতে হবে।
 * কিন্তু প্রথম সারি এবং প্রথম কলাম নিজেদের জন্যই একটি স্পেশাল কেস, তাই এদের জন্য দুটি ভেরিয়েবল (firstRowZero, firstColZero) রাখব।
 * 
 * Time Complexity: O(m * n) - ম্যাট্রিক্স দুবার ট্রাভার্স করছি।
 * Space Complexity: O(1) - ইন-প্লেস সমাধান।
 */