#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

class Solution {
private:
    // আগের সমস্যার কোড (Largest Rectangle in Histogram)
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();
        stack<int> st;
        int maxArea = 0;
        for (int i = 0; i <= n; i++) {
            int currentHeight = (i == n) ? 0 : heights[i];
            while (!st.empty() && currentHeight < heights[st.top()]) {
                int h = heights[st.top()]; st.pop();
                int width = st.empty() ? i : i - st.top() - 1;
                maxArea = max(maxArea, h * width);
            }
            st.push(i);
        }
        return maxArea;
    }

public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) return 0;
        
        int rows = matrix.size();
        int cols = matrix[0].size();
        
        vector<int> heights(cols, 0); // বর্তমান হিস্টোগ্রাম
        int maxArea = 0;
        
        for (int i = 0; i < rows; i++) {
            // হিস্টোগ্রাম আপডেট করা
            for (int j = 0; j < cols; j++) {
                if (matrix[i][j] == '1') {
                    heights[j] += 1;
                } else {
                    heights[j] = 0; // '0' পেলে ভিত্তি ভেঙে যায়
                }
            }
            // বর্তমান রো এর হিস্টোগ্রাম থেকে ম্যাক্স এরিয়া বের করা
            maxArea = max(maxArea, largestRectangleArea(heights));
        }
        
        return maxArea;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<vector<char>> matrix = {
        {'1','0','1','0','0'},
        {'1','0','1','1','1'},
        {'1','1','1','1','1'},
        {'1','0','0','1','0'}
    };
    cout << "Maximal Rectangle Area: " << sol.maximalRectangle(matrix) << endl; // Output: 6
    return 0;
}
























/*
 * Problem: 85. Maximal Rectangle (LeetCode Hard)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * 0 এবং 1 দ্বারা গঠিত একটি 2D ম্যাট্রিক্স দেওয়া আছে। এর মধ্যে থাকা শুধু 1 দিয়ে তৈরি সবচেয়ে বড় আয়তক্ষেত্র বের করতে হবে।
 * 
 * Optimal Approach (Building upon Largest Rectangle in Histogram):
 * এই সমস্যাটিকে আমরা আগের সমস্যা "Largest Rectangle in Histogram" এর মাধ্যমে সলভ করতে পারি!
 * আমরা ম্যাট্রিক্সের প্রতিটি রো (row) কে একেকটি হিস্টোগ্রামের বেস (base) হিসেবে ধরে নেব।
 * যদি কোনো সেলের মান '1' হয়, তবে আমরা হিস্টোগ্রামের উচ্চতা 1 বাড়াব।
 * যদি '0' হয়, তবে হিস্টোগ্রামের উচ্চতা 0 হয়ে যাবে (কারণ আয়তক্ষেত্র ভেঙে গেছে)।
 * প্রতিটি রো এর জন্য হিস্টোগ্রাম আপডেট করে `largestRectangleArea` ফাংশনটি কল করব এবং সর্বোচ্চ এরিয়া মনে রাখব।
 * 
 * Time Complexity: O(R * C) - যেখানে R হলো রো এবং C হলো কলাম সংখ্যা।
 * Space Complexity: O(C) - হিস্টোগ্রাম অ্যারে এবং স্ট্যাকের জন্য।
 */