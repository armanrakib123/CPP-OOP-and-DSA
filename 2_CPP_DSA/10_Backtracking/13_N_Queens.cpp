#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
private:
    void solve(int row, int n, vector<string>& board, vector<vector<string>>& result, 
               vector<bool>& cols, vector<bool>& diag1, vector<bool>& diag2) {
        
        if (row == n) {
            result.push_back(board);
            return;
        }
        
        for (int col = 0; col < n; col++) {
            // যদি এই কলাম বা কোনো ডায়াগোনালে আগে রানী বসে থাকে, তবে স্কিপ করো
            if (cols[col] || diag1[row + col] || diag2[row - col + n - 1]) {
                continue;
            }
            
            // রানী বসানো হলো
            board[row][col] = 'Q';
            cols[col] = true;
            diag1[row + col] = true;
            diag2[row - col + n - 1] = true;
            
            // পরের রো তে যাও
            solve(row + 1, n, board, result, cols, diag1, diag2);
            
            // Backtracking: রানী সরিয়ে ফেলা
            board[row][col] = '.';
            cols[col] = false;
            diag1[row + col] = false;
            diag2[row - col + n - 1] = false;
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> result;
        vector<string> board(n, string(n, '.'));
        
        vector<bool> cols(n, false);
        vector<bool> diag1(2 * n - 1, false); // Anti-diagonal (row + col)
        vector<bool> diag2(2 * n - 1, false); // Main diagonal (row - col)
        
        solve(0, n, board, result, cols, diag1, diag2);
        
        return result;
    }
};

int main() {
    int n = 4;
    
    Solution sol;
    vector<vector<string>> res = sol.solveNQueens(n);
    
    cout << "N-Queens Solutions for N=" << n << ":\n";
    for (auto& board : res) {
        for (string row : board) {
            cout << row << endl;
        }
        cout << "------\n";
    }
    // Output: 2 solutions for N=4
    
    return 0;
}
























/*
 * Problem: 51. N-Queens (LeetCode Hard) - **FAANG Classical Problem**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি N x N দাবার বোর্ডে N টি রানী (Queens) এমনভাবে বসাতে হবে যেন কেউ কাউকে আক্রমণ (attack) করতে না পারে।
 * রানী সোজা এবং কোণাকুণি (horizontally, vertically, diagonally) আক্রমণ করতে পারে।
 * 
 * Optimal Approach (Backtracking with Sets/Arrays):
 * আমরা প্রতি রো (Row) তে একটি করে রানী বসানোর চেষ্টা করব।
 * রানী বসানোর সময় চেক করতে হবে যে সেই কলাম, বা কোণাকুণি লাইনে অন্য কোনো রানী আছে কিনা।
 * 
 * চেক করার জন্য O(1) উপায়:
 * ১. Columns: একটি `col` অ্যারে (সাইজ N) ব্যবহার করব।
 * ২. Main Diagonal (টপ-লেফট থেকে বটম-রাইট): এই ডায়াগোনালে থাকা প্রতিটি সেলের `row - col` এর মান সমান থাকে। 
 *    মানটি নেগেটিভ হতে পারে, তাই `row - col + N - 1` করে পজিটিভ ইনডেক্স বানাব।
 * ৩. Anti-Diagonal (টপ-রাইট থেকে বটম-লেফট): এই ডায়াগোনালে থাকা প্রতিটি সেলের `row + col` এর মান সমান থাকে।
 * 
 * Time Complexity: O(N!) - প্রথম রো তে N অপশন, ২য় রো তে N-1, ...
 * Space Complexity: O(N^2) - বোর্ডের জন্য।
 */