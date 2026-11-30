#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
private:
    void solve(int row, int col, vector<vector<int>>& m, int n, string path, vector<string>& result) {
        // Base case: Destination reached
        if (row == n - 1 && col == n - 1) {
            result.push_back(path);
            return;
        }
        
        // বর্তমান ঘরকে ভিজিটেড মার্ক করা (দেয়াল বানিয়ে দেওয়া)
        m[row][col] = 0;
        
        // Lexicographical order: D, L, R, U
        
        // Down
        if (row + 1 < n && m[row + 1][col] == 1) {
            solve(row + 1, col, m, n, path + 'D', result);
        }
        // Left
        if (col - 1 >= 0 && m[row][col - 1] == 1) {
            solve(row, col - 1, m, n, path + 'L', result);
        }
        // Right
        if (col + 1 < n && m[row][col + 1] == 1) {
            solve(row, col + 1, m, n, path + 'R', result);
        }
        // Up
        if (row - 1 >= 0 && m[row - 1][col] == 1) {
            solve(row - 1, col, m, n, path + 'U', result);
        }
        
        // Backtrack: আবার হাঁটার পথ বানিয়ে দেওয়া
        m[row][col] = 1;
    }

public:
    vector<string> findPath(vector<vector<int>>& m, int n) {
        vector<string> result;
        // যদি শুরু বা শেষ ঘরেই বাধা থাকে
        if (m[0][0] == 0 || m[n - 1][n - 1] == 0) return result;
        
        solve(0, 0, m, n, "", result);
        return result;
    }
};

int main() {
    int n = 4;
    vector<vector<int>> m = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };
    
    Solution sol;
    vector<string> res = sol.findPath(m, n);
    
    cout << "Rat in a Maze Paths:\n";
    for (string path : res) {
        cout << path << " ";
    }
    cout << endl;
    // Output: DDRDRR DRDDRR
    
    return 0;
}
























/*
 * Problem: Rat in a Maze Problem - I (GFG / Interview Classic) - **FAANG standard path finding**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি N x N গ্রিড (Maze) দেওয়া আছে। 0 মানে দেয়াল, 1 মানে হাঁটার পথ।
 * ইঁদুরটি (Rat) (0,0) থেকে শুরু করে (N-1, N-1) এ পৌঁছাতে চায়।
 * ইঁদুরটি Up (U), Down (D), Left (L), Right (R) এই ৪ দিকে যেতে পারে।
 * ইঁদুরটির গন্তব্যে পৌঁছানোর সম্ভাব্য সবগুলো পথের ডিরেকশন স্ট্রিং (lexicographical order এ) বের করতে হবে।
 * 
 * Optimal Approach (DFS / Backtracking):
 * ১. (0,0) থেকে শুরু করব। যদি শুরু বা শেষের ঘরে 0 (দেয়াল) থাকে, তবে কোনো পথ নেই।
 * ২. Lexicographical order মেইনটেইন করার জন্য আমরা D, L, R, U এই সিরিয়ালে (অ্যালফাবেটিক্যালি) কল করব।
 * ৩. যে সেলে ভিজিট করব তাকে 0 বানিয়ে দেব (যাতে লুপে না পড়ে যায়)।
 * ৪. চারদিকে রিকার্সিভলি কল করার পর সেলটিকে আবার 1 বানিয়ে দেব (Backtracking)।
 * ৫. যখন `(row == n-1 && col == n-1)` হবে, তখন `current_path` স্ট্রিংটিকে `result` এ সেভ করব।
 * 
 * Time Complexity: O(4^(N^2)) - সবচেয়ে খারাপ ক্ষেত্রে।
 * Space Complexity: O(L * X) - L হলো পথের দৈর্ঘ্য, X হলো মোট পথ। রিকার্সন স্ট্যাক O(N^2)।
 */