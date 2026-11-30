#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        vector<int> result;
        if (matrix.empty()) return result;
        
        int top = 0;
        int bottom = matrix.size() - 1;
        int left = 0;
        int right = matrix[0].size() - 1;
        
        while (top <= bottom && left <= right) {
            // 1. Traverse from Left to Right
            for (int i = left; i <= right; i++) {
                result.push_back(matrix[top][i]);
            }
            top++; // Top boundary এক ধাপ নিচে নামালাম
            
            // 2. Traverse from Top to Bottom
            for (int i = top; i <= bottom; i++) {
                result.push_back(matrix[i][right]);
            }
            right--; // Right boundary এক ধাপ বামে সরালাম
            
            // যদি top > bottom হয়ে যায়, তার মানে আর কোনো row বাকি নেই
            if (top <= bottom) {
                // 3. Traverse from Right to Left
                for (int i = right; i >= left; i--) {
                    result.push_back(matrix[bottom][i]);
                }
                bottom--; // Bottom boundary এক ধাপ উপরে উঠালাম
            }
            
            // যদি left > right হয়ে যায়, তার মানে আর কোনো column বাকি নেই
            if (left <= right) {
                // 4. Traverse from Bottom to Top
                for (int i = bottom; i >= top; i--) {
                    result.push_back(matrix[i][left]);
                }
                left++; // Left boundary এক ধাপ ডানে সরালাম
            }
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> matrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    
    vector<int> result = sol.spiralOrder(matrix);
    
    cout << "Spiral Order: [";
    for (int i = 0; i < result.size(); i++) {
        cout << result[i] << (i == result.size() - 1 ? "" : ", ");
    }
    cout << "]" << endl; // Output: [1, 2, 3, 6, 9, 8, 7, 4, 5]
    
    return 0;
}
























/*
 * Problem: 54. Spiral Matrix (LeetCode Medium)
 * 
 * Approach & Intuition:
 * একটি m x n ম্যাট্রিক্স দেওয়া আছে। আমাদের ম্যাট্রিক্সের সবগুলো উপাদানকে স্পাইরাল অর্ডারে (ঘড়ির কাঁটার দিকে বা spiral) একটি অ্যারেতে রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Four Boundaries Simulation):
 * আমরা ম্যাট্রিক্সের চারপাশের জন্য ৪টি বাউন্ডারি (top, bottom, left, right) ডিক্লেয়ার করব। 
 * এরপর একটি লুপ চালাব যতক্ষণ না top <= bottom && left <= right হয়।
 * লুপের ভেতরে ৪টি লুপ থাকবে:
 * 1. Left থেকে Right (top row প্রিন্ট করা) -> এরপর top++ 
 * 2. Top থেকে Bottom (right col প্রিন্ট করা) -> এরপর right--
 * 3. Right থেকে Left (bottom row প্রিন্ট করা) -> এরপর bottom-- (অবশ্যই চেক করতে হবে top <= bottom)
 * 4. Bottom থেকে Top (left col প্রিন্ট করা) -> এরপর left++ (অবশ্যই চেক করতে হবে left <= right)
 * 
 * Time Complexity: O(m * n) - প্রতিটি উপাদান একবারই ভিজিট করা হচ্ছে।
 * Space Complexity: O(1) - (আউটপুট অ্যারে ছাড়া) কোনো অতিরিক্ত স্পেস নেই।
 */