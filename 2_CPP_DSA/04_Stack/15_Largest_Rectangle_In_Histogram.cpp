#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();
        stack<int> st; // ইনডেক্স রাখার স্ট্যাক
        int maxArea = 0;
        
        for (int i = 0; i <= n; i++) {
            // শেষে একটি 0 উচ্চতার ডামি বার কল্পনা করছি যাতে স্ট্যাকে থাকা সব বার প্রসেস হয়ে যায়
            int currentHeight = (i == n) ? 0 : heights[i];
            
            while (!st.empty() && currentHeight < heights[st.top()]) {
                int h = heights[st.top()]; // আয়তক্ষেত্রের উচ্চতা
                st.pop();
                
                // বামদিকের সীমানা নির্ধারণ
                int width;
                if (st.empty()) {
                    width = i; // যদি স্ট্যাক খালি হয়, তার মানে এটি শুরু থেকেই প্রসারিত
                } else {
                    width = i - st.top() - 1; // ডান সীমানা - বাম সীমানা - 1
                }
                
                maxArea = max(maxArea, h * width); // সর্বোচ্চ ক্ষেত্রফল আপডেট
            }
            
            st.push(i);
        }
        
        return maxArea;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<int> heights = {2, 1, 5, 6, 2, 3};
    cout << "Max Rectangle Area: " << sol.largestRectangleArea(heights) << endl; // Output: 10
    return 0;
}





























/*
 * Problem: 84. Largest Rectangle in Histogram (LeetCode Hard) - **FAANG Favorite**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি হিস্টোগ্রাম (Histogram) দেওয়া আছে যেখানে প্রতিটি বারের প্রস্থ 1 এবং উচ্চতা অ্যারেতে দেওয়া আছে।
 * আমাদের এমন একটি আয়তক্ষেত্র (Rectangle) বের করতে হবে যার ক্ষেত্রফল সর্বোচ্চ।
 * 
 * Optimal Approach (Monotonic Increasing Stack):
 * একটি আয়তক্ষেত্রের উচ্চতা নির্ভর করে তার ভেতরের সবচেয়ে ছোট (minimum) বারের উপর।
 * আমরা একটি স্ট্যাক নেব যেখানে বারগুলোর ইনডেক্স ইনক্রিজিং (increasing) অর্ডারে থাকবে।
 * যখনই আমরা এমন কোনো বার পাব যা স্ট্যাকের টপের বারের চেয়ে ছোট, তার মানে হলো 
 * স্ট্যাকের টপের বারটির জন্য আমরা ডানদিকের সীমানা (right boundary) পেয়ে গেছি! 
 * আর বামদিকের সীমানা (left boundary) হলো স্ট্যাকের আগের এলিমেন্টটি।
 * তখন আমরা টপ এলিমেন্টটি পপ করে তার ক্ষেত্রফল হিসাব করব: Area = height * width. 
 * width = (বর্তমান ইনডেক্স - বামদিকের সীমানা - 1).
 * 
 * Time Complexity: O(n) - প্রতিটি বার একবার পুশ এবং একবার পপ হয়।
 * Space Complexity: O(n) - স্ট্যাকের জন্য।
 */