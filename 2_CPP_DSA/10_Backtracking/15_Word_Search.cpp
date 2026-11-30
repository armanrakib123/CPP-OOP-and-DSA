#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
private:
    bool dfs(vector<vector<char>>& board, string& word, int r, int c, int index) {
        // Base case: যদি পুরো শব্দটি পাওয়া যায়
        if (index == word.length()) return true;
        
        int m = board.size();
        int n = board[0].size();
        
        // Boundary check and matching check
        if (r < 0 || c < 0 || r >= m || c >= n || board[r][c] != word[index]) {
            return false;
        }
        
        // বর্তমান সেলকে ভিজিটেড মার্ক করা (In-place)
        char temp = board[r][c];
        board[r][c] = '#';
        
        // চারদিকে এক্সপ্লোর করা (Up, Down, Left, Right)
        bool found = dfs(board, word, r - 1, c, index + 1) ||
                     dfs(board, word, r + 1, c, index + 1) ||
                     dfs(board, word, r, c - 1, index + 1) ||
                     dfs(board, word, r, c + 1, index + 1);
                     
        // Backtrack: সেলটিকে আগের অবস্থায় ফিরিয়ে আনা
        board[r][c] = temp;
        
        return found;
    }

public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size();
        int n = board[0].size();
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                // যদি প্রথম অক্ষর মিলে যায়, তবেই DFS শুরু করব
                if (board[i][j] == word[0] && dfs(board, word, i, j, 0)) {
                    return true;
                }
            }
        }
        
        return false;
    }
};

int main() {
    vector<vector<char>> board = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'}
    };
    string word = "ABCCED";
    
    Solution sol;
    cout << "Word Search (" << word << "): " << (sol.exist(board, word) ? "Found" : "Not Found") << endl; 
    // Output: Found
    
    return 0;
}


























/*
 * Problem: 79. Word Search (LeetCode Medium) - **FAANG Matrix DFS / Backtracking**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি M x N ক্যারেক্টার গ্রিড এবং একটি শব্দ (word) দেওয়া আছে। 
 * পাশাপাশি (horizontally বা vertically) অক্ষরগুলো মিলিয়ে ওই শব্দটি তৈরি করা যায় কিনা চেক করতে হবে।
 * একটি সেলের অক্ষর একটি শব্দের জন্য মাত্র একবারই ব্যবহার করা যাবে।
 * 
 * Optimal Approach (DFS + Backtracking):
 * ১. গ্রিডের প্রতিটি সেল থেকে আমরা DFS শুরু করার চেষ্টা করব, যদি সেই সেলের অক্ষরটি শব্দের প্রথম অক্ষরের সাথে মিলে যায়।
 * ২. `dfs(r, c, index)` ফাংশন চেক করবে বর্তমান (r, c) এর অক্ষরটি `word[index]` এর সমান কিনা।
 * ৩. যদি মিলে যায়, আমরা সেলটিকে ভিজিটেড মার্ক করব (অক্ষরটিকে সাময়িকভাবে '#' করে দিয়ে, যাতে এক্সট্রা স্পেস না লাগে)।
 * ৪. এরপর চারদিকে (Up, Down, Left, Right) রিকার্সিভলি খুঁজব।
 * ৫. যদি কোনো এক দিক থেকে `true` আসে, তবে আমরা শব্দটি পেয়ে গেছি।
 * ৬. যদি না পাওয়া যায়, তবে সেলটিকে আবার আগের অক্ষরে ফিরিয়ে আনব (Backtracking)।
 * 
 * Time Complexity: O(M * N * 3^L) - M*N হলো সেলের সংখ্যা। প্রতিটি সেল থেকে আমরা ৩টি ডিরেকশনে (যেদিক থেকে এসেছি সেটা বাদে) যেতে পারি, L হলো শব্দের দৈর্ঘ্য।
 * Space Complexity: O(L) - রিকার্সন স্ট্যাক (শব্দের দৈর্ঘ্য)।
 */