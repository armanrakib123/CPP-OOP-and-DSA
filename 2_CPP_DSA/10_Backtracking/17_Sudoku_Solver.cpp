#include <iostream>
#include <vector>

using namespace std;

class Solution {
private:
    bool isValid(vector<vector<char>>& board, int row, int col, char c) {
        for (int i = 0; i < 9; i++) {
            // রো তে চেক
            if (board[row][i] == c) return false;
            
            // কলামে চেক
            if (board[i][col] == c) return false;
            
            // 3x3 ব্লকে চেক
            // 3 * (row / 3) দিয়ে ব্লকের শুরুর রো ইনডেক্স পাওয়া যায়।
            if (board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == c) return false;
        }
        return true;
    }

    bool solve(vector<vector<char>>& board) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                
                if (board[i][j] == '.') { // ফাঁকা ঘর পেলে
                    for (char c = '1'; c <= '9'; c++) {
                        if (isValid(board, i, j, c)) {
                            board[i][j] = c; // বসানো
                            
                            if (solve(board)) {
                                return true; // যদি বাকি বোর্ড সলভ হয়
                            }
                            
                            board[i][j] = '.'; // Backtrack
                        }
                    }
                    return false; // 1-9 কোনোটি দিয়েই সলভ হলো না
                }
            }
        }
        return true; // কোনো ফাঁকা ঘর নেই মানে সলভ হয়ে গেছে
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        solve(board);
    }
};

int main() {
    vector<vector<char>> board = {
        {'5','3','.','.','7','.','.','.','.'},
        {'6','.','.','1','9','5','.','.','.'},
        {'.','9','8','.','.','.','.','6','.'},
        {'8','.','.','.','6','.','.','.','3'},
        {'4','.','.','8','.','3','.','.','1'},
        {'7','.','.','.','2','.','.','.','6'},
        {'.','6','.','.','.','.','2','8','.'},
        {'.','.','.','4','1','9','.','.','5'},
        {'.','.','.','.','8','.','.','7','9'}
    };
    
    Solution sol;
    sol.solveSudoku(board);
    
    cout << "Solved Sudoku:\n";
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
    
    return 0;
}



























/*
 * Problem: 37. Sudoku Solver (LeetCode Hard) - **FAANG Classic Puzzle**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি 9x9 সুডোকু বোর্ড দেওয়া আছে, যেখানে কিছু ঘর ফাঁকা ('.') আছে। আমাদের বোর্ডটি সমাধান করতে হবে।
 * নিয়ম: প্রতিটি রো, প্রতিটি কলাম, এবং প্রতিটি 3x3 সাব-গ্রিডে 1 থেকে 9 পর্যন্ত সংখ্যাগুলো একবার করেই থাকতে পারবে।
 * 
 * Optimal Approach (Backtracking):
 * ১. বোর্ডের প্রতিটি সেলে লুপ চালিয়ে প্রথম ফাঁকা ('.') ঘরটি বের করব।
 * ২. সেই ঘরে 1 থেকে 9 পর্যন্ত সংখ্যাগুলো বসানোর চেষ্টা করব।
 * ৩. `isValid()` ফাংশন দিয়ে চেক করব ওই সংখ্যাটি ওই ঘরে বসানো নিয়মসম্মত কিনা (রো, কলাম, এবং 3x3 ব্লকে আগে থেকে আছে কিনা)।
 * ৪. যদি ভ্যালিড হয়, তবে সংখ্যাটি বসিয়ে রিকার্সিভলি পরের ফাঁকা ঘরের জন্য কল করব।
 * ৫. যদি রিকার্সন `true` রিটার্ন করে (পুরো বোর্ড সলভড), তবে আমরাও `true` রিটার্ন করব।
 * ৬. যদি কোনো সংখ্যাতেই সলভ না হয়, তবে ব্যাকট্র্যাক করে আবার ঘরটিকে '.' বানিয়ে দেব এবং `false` রিটার্ন করব।
 * 
 * Time Complexity: O(9^(M)), যেখানে M হলো ফাঁকা ঘরের সংখ্যা।
 * Space Complexity: O(81) = O(1) (রিকার্সন স্ট্যাক)।
 */