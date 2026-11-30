#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void dfs(vector<vector<char>>& board, int r, int c) {
        int rows = board.size();
        int cols = board[0].size();
        
        if (r < 0 || c < 0 || r >= rows || c >= cols || board[r][c] != 'O') {
            return;
        }
        
        // সেফ 'O' কে 'T' দিয়ে মার্ক করা
        board[r][c] = 'T';
        
        dfs(board, r + 1, c);
        dfs(board, r - 1, c);
        dfs(board, r, c + 1);
        dfs(board, r, c - 1);
    }

public:
    void solve(vector<vector<char>>& board) {
        if (board.empty()) return;
        
        int rows = board.size();
        int cols = board[0].size();
        
        // ১. প্রথম ও শেষ রো (Top and Bottom Row) থেকে DFS
        for (int j = 0; j < cols; j++) {
            if (board[0][j] == 'O') dfs(board, 0, j);
            if (board[rows - 1][j] == 'O') dfs(board, rows - 1, j);
        }
        
        // ২. প্রথম ও শেষ কলাম (Left and Right Column) থেকে DFS
        for (int i = 0; i < rows; i++) {
            if (board[i][0] == 'O') dfs(board, i, 0);
            if (board[i][cols - 1] == 'O') dfs(board, i, cols - 1);
        }
        
        // ৩. পুরো গ্রিড প্রসেস করা ('O' -> 'X' এবং 'T' -> 'O')
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j] == 'O') {
                    board[i][j] = 'X'; // Captured
                } else if (board[i][j] == 'T') {
                    board[i][j] = 'O'; // Safe
                }
            }
        }
    }
};

int main() {
    vector<vector<char>> board = {
        {'X', 'X', 'X', 'X'},
        {'X', 'O', 'O', 'X'},
        {'X', 'X', 'O', 'X'},
        {'X', 'O', 'X', 'X'}
    };
    
    Solution sol;
    sol.solve(board);
    
    cout << "Board after solving:\n";
    for (int i = 0; i < board.size(); i++) {
        for (int j = 0; j < board[0].size(); j++) {
            cout << board[i][j] << " ";
        }
        cout << "\n";
    }
    // Output:
    // X X X X 
    // X X X X 
    // X X X X 
    // X O X X 
    
    return 0;
}


















/*
 * Problem: 130. Surrounded Regions (LeetCode Medium) - **FAANG Core**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * গ্রিডে 'X' এবং 'O' আছে। যেসব 'O' চারদিক থেকে (উপরে, নিচে, ডানে, বামে) 'X' দ্বারা ঘেরা, 
 * তাদের সবাইকে 'X' এ রূপান্তর (capture) করতে হবে।
 * তবে, গ্রিডের বর্ডারে (boundary) থাকা 'O' গুলোকে ঘেরা সম্ভব নয়। তাই বর্ডারের 'O' এবং তাদের সাথে যুক্ত থাকা ভেতরের 'O' গুলো কখনও 'X' হবে না।
 * 
 * Optimal Approach (Boundary DFS):
 * এটি "Pacific Atlantic" এর মতোই Reverse Thinking। 
 * ১. আমরা শুধু গ্রিডের ৪টি বর্ডারে লুপ চালাব। যেখানেই 'O' পাব, সেখান থেকে DFS চালিয়ে বর্ডারের সাথে যুক্ত সব 'O' গুলোকে একটি স্পেশাল ক্যারেক্টার 'T' (Safe) বানিয়ে দেব।
 * ২. এরপর পুরো গ্রিডে লুপ চালাব। 
 *    - যেসব 'O' এখনও 'O' আছে, তার মানে তারা বর্ডারের সাথে যুক্ত নয় এবং 'X' দিয়ে ঘেরা। তাদের আমরা 'X' বানিয়ে দেব।
 *    - যেসব 'T' আছে, সেগুলো আসলে Safe 'O'। তাদের আবার 'O' বানিয়ে দেব।
 * 
 * Time Complexity: O(R * C)
 * Space Complexity: O(R * C) - DFS স্ট্যাকের জন্য।
 */