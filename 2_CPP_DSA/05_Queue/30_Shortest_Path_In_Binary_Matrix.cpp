#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        
        // স্টার্ট বা এন্ড ব্লকড থাকলে
        if (grid[0][0] == 1 || grid[n-1][n-1] == 1) return -1;
        
        queue<pair<pair<int, int>, int>> q; // {{r, c}, path_length}
        q.push({{0, 0}, 1});
        grid[0][0] = 1; // ভিজিটেড হিসেবে '1' মার্ক করা (গ্রিড নিজে মডিফাই করছি এক্সট্রা মেমরি বাঁচাতে)
        
        // ৮টি দিক (Up, Down, Left, Right + 4 Diagonals)
        vector<pair<int, int>> directions = {
            {-1, 0}, {1, 0}, {0, -1}, {0, 1},
            {-1, -1}, {-1, 1}, {1, -1}, {1, 1}
        };
        
        while (!q.empty()) {
            auto curr = q.front();
            q.pop();
            
            int r = curr.first.first;
            int c = curr.first.second;
            int length = curr.second;
            
            // শেষ সেলে পৌঁছালে
            if (r == n - 1 && c == n - 1) {
                return length;
            }
            
            for (auto dir : directions) {
                int nr = r + dir.first;
                int nc = c + dir.second;
                
                // ভ্যালিড এবং '0' কিনা
                if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 0) {
                    grid[nr][nc] = 1; // ভিজিটেড মার্ক করা
                    q.push({{nr, nc}, length + 1});
                }
            }
        }
        
        return -1;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> grid = {
        {0, 0, 0},
        {1, 1, 0},
        {1, 1, 0}
    };
    cout << "Shortest Path: " << sol.shortestPathBinaryMatrix(grid) << endl; // Output: 4 ( (0,0)->(0,1)->(1,2)->(2,2) )
    return 0;
}




























/*
 * Problem: 1091. Shortest Path in Binary Matrix (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি n x n বাইনারি গ্রিড দেওয়া আছে। আমাদের শুরুর ঘর (0, 0) থেকে শেষ ঘর (n-1, n-1) এ যাওয়ার সবচেয়ে ছোট পথ (shortest path) বের করতে হবে।
 * আমরা ৮টি ভিন্ন দিকে (ডায়াগোনাল সহ) নড়াচড়া করতে পারি। 
 * গ্রিডের যে ঘরগুলোর মান '0', শুধুমাত্র সেগুলো দিয়েই আমরা যেতে পারব।
 * 
 * Optimal Approach (BFS):
 * যেহেতু আমরা সমান ভ্যালুর ৮টি দিকে শর্টেস্ট পাথ বের করতে চাই, BFS ব্যবহার করব।
 * ১. শুরুতে চেক করব (0,0) অথবা (n-1, n-1) এর মান '1' কি না। হলে সরাসরি -1 রিটার্ন।
 * ২. Queue তে শুরুর পজিশন এবং পাথ লেন্থ {row, col, path_len} = {0, 0, 1} পুশ করব।
 * ৩. প্রতি ধাপে ৮টি দিক চেক করব। যদি ভ্যালিড এবং '0' হয়, তবে ভিজিটেড মার্ক করে Queue তে পুশ করব।
 * ৪. গন্তব্যে পৌঁছালে পাথ লেন্থ রিটার্ন করব।
 * 
 * Time Complexity: O(N^2) - যেহেতু গ্রিডের সর্বোচ্চ N^2 টি সেল আছে।
 * Space Complexity: O(N^2)
 */