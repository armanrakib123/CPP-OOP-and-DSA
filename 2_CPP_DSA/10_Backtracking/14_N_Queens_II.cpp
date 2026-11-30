#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    int count = 0;

    void solve(int row, int n, vector<bool>& cols, vector<bool>& diag1, vector<bool>& diag2) {
        if (row == n) {
            count++; // একটি ভ্যালিড কনফিগারেশন পাওয়া গেছে
            return;
        }
        
        for (int col = 0; col < n; col++) {
            if (cols[col] || diag1[row + col] || diag2[row - col + n - 1]) {
                continue;
            }
            
            // মার্ক করা
            cols[col] = true;
            diag1[row + col] = true;
            diag2[row - col + n - 1] = true;
            
            solve(row + 1, n, cols, diag1, diag2);
            
            // আনমার্ক করা (Backtrack)
            cols[col] = false;
            diag1[row + col] = false;
            diag2[row - col + n - 1] = false;
        }
    }

public:
    int totalNQueens(int n) {
        count = 0;
        vector<bool> cols(n, false);
        vector<bool> diag1(2 * n - 1, false);
        vector<bool> diag2(2 * n - 1, false);
        
        solve(0, n, cols, diag1, diag2);
        
        return count;
    }
};

int main() {
    int n = 4;
    
    Solution sol;
    cout << "Total Solutions for N-Queens (" << n << "): " << sol.totalNQueens(n) << endl; 
    // Output: 2
    
    int n2 = 8;
    cout << "Total Solutions for N-Queens (" << n2 << "): " << sol.totalNQueens(n2) << endl; 
    // Output: 92
    
    return 0;
}























/*
 * Problem: 52. N-Queens II (LeetCode Hard)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি N-Queens I এর মতোই, তবে এখানে পুরো দাবার বোর্ডের সলিউশন প্রিন্ট করার দরকার নেই।
 * শুধু বলতে হবে কতগুলো ভ্যালিড সলিউশন বা কনফিগারেশন আছে।
 * 
 * Optimal Approach (Backtracking with Bitmasking OR Array Counters):
 * আমরা N-Queens I এর মতোই `cols`, `diag1`, এবং `diag2` ট্র্যাকিং অ্যারে ব্যবহার করব। 
 * তবে এবার বোর্ড স্টোর না করে শুধু একটি গ্লোবাল/রেফারেন্স `count` ভ্যারিয়েবল বাড়াব।
 * 
 * Time Complexity: O(N!)
 * Space Complexity: O(N) - ট্র্যাকিং অ্যারে এবং রিকার্সন স্ট্যাক। 
 */