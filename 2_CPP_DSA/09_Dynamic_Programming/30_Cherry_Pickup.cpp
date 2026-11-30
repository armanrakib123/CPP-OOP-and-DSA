#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
private:
    int n;
    int memo[50][50][50];
    
    int dp(int r1, int c1, int r2, vector<vector<int>>& grid) {
        int c2 = r1 + c1 - r2;
        
        // Out of bounds বা Thorn (-1)
        if (r1 >= n || c1 >= n || r2 >= n || c2 >= n || 
            grid[r1][c1] == -1 || grid[r2][c2] == -1) {
            return -1e9; // Negative infinity
        }
        
        // দুজনেই গন্তব্যে পৌঁছালে
        if (r1 == n - 1 && c1 == n - 1) {
            return grid[n - 1][n - 1];
        }
        
        if (memo[r1][c1][r2] != -1) {
            return memo[r1][c1][r2];
        }
        
        int cherries = 0;
        // যদি দুজন একই ঘরে থাকে
        if (r1 == r2 && c1 == c2) {
            cherries = grid[r1][c1];
        } else {
            // আলাদা ঘরে থাকলে
            cherries = grid[r1][c1] + grid[r2][c2];
        }
        
        // 4টি পসিবল মুভ (দুজনেই Right, দুজনেই Down, ১জন Right অন্যজন Down...)
        int maxMove = max({
            dp(r1 + 1, c1, r2 + 1, grid),     // Down, Down
            dp(r1, c1 + 1, r2, grid),         // Right, Right
            dp(r1 + 1, c1, r2, grid),         // Down, Right
            dp(r1, c1 + 1, r2 + 1, grid)      // Right, Down
        });
        
        return memo[r1][c1][r2] = cherries + maxMove;
    }

public:
    int cherryPickup(vector<vector<int>>& grid) {
        n = grid.size();
        
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                for (int k = 0; k < n; k++)
                    memo[i][j][k] = -1;
                    
        int ans = dp(0, 0, 0, grid);
        return max(0, ans); // যদি গন্তব্যে পৌঁছানো সম্ভব না হয় তবে 0
    }
};

int main() {
    vector<vector<int>> grid = {
        {0, 1, -1},
        {1, 0, -1},
        {1, 1,  1}
    };
    
    Solution sol;
    cout << "Max Cherries Picked: " << sol.cherryPickup(grid) << endl; 
    // Output: 5
    
    return 0;
}


























/*
 * Problem: 741. Cherry Pickup (LeetCode Hard) - **FAANG 3D/4D DP Ultimate**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি N x N গ্রিডে আপনি টপ-লেফট (0,0) থেকে বটম-রাইট (N-1, N-1) এ যাবেন চেরি (1) সংগ্রহ করতে। 
 * এরপর আবার (N-1, N-1) থেকে (0,0) তে ফিরে আসবেন। (যাওয়ার সময় Right ও Down, আসার সময় Left ও Up)।
 * -1 হলো কাঁটা (Thorn), যা পার হওয়া যাবে না। 
 * সর্বোচ্চ কতগুলো চেরি সংগ্রহ করতে পারবেন?
 * 
 * Optimal Approach (Two paths simultaneously / 3D DP):
 * একবার গিয়ে আবার ফিরে আসা অনেক জটিল (কারণ গ্রিড মডিফাই হয়ে যায়)।
 * এর চেয়ে ভালো উপায় হলো: আমরা (0,0) থেকে একসাথে দুজন মানুষকে (Path 1 এবং Path 2) গন্তব্যের দিকে (Right ও Down) পাঠাব। 
 * 
 * তাদের স্টেপ সংখ্যা সবসময় সমান হবে। 
 * ধরি, দুজনই `t` বার মুভ করেছে। 
 * মানুষ ১ এর অবস্থান: (r1, c1) -> `r1 + c1 = t`
 * মানুষ ২ এর অবস্থান: (r2, c2) -> `r2 + c2 = t`
 * তাই, আমাদের শুধু 3টি স্টেট দরকার: `r1, c1, r2` (কারণ `c2 = r1 + c1 - r2`)।
 * 
 * যদি তারা একই সেলে পৌঁছায় (r1 == r2), তবে আমরা একবারই চেরি নেব।
 * না হলে দুজনের চেরি আলাদাভাবে যোগ করব।
 * 
 * Time Complexity: O(N^3)
 * Space Complexity: O(N^3)
 */