#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        if (points.empty()) return 0;
        
        // End point অনুযায়ী সর্ট
        sort(points.begin(), points.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        
        int arrows = 1;
        int current_arrow_pos = points[0][1];
        
        for (int i = 1; i < points.size(); i++) {
            // যদি ওভারল্যাপ না করে (আগের তীর দিয়ে ফাটানো যাবে না)
            if (points[i][0] > current_arrow_pos) {
                arrows++;
                current_arrow_pos = points[i][1];
            }
        }
        
        return arrows;
    }
};

int main() {
    vector<vector<int>> points = {{10,16}, {2,8}, {1,6}, {7,12}};
    
    Solution sol;
    cout << "Minimum Arrows: " << sol.findMinArrowShots(points) << endl; 
    // Output: 2 (Arrow 1 at x=6, Arrow 2 at x=12)
    
    return 0;
}

























/*
 * Problem: 452. Minimum Number of Arrows to Burst Balloons (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু বেলুনের ব্যাসার্ধ বা বিস্তৃতি `[Xstart, Xend]` দেওয়া আছে।
 * আপনি একটি তীর (arrow) খাড়াভাবে মারলে তা ওই রেঞ্জে থাকা সব বেলুন ফাটিয়ে দেবে।
 * সবগুলো বেলুন ফাটাতে সর্বনিম্ন কয়টি তীর লাগবে?
 * 
 * Optimal Approach (Greedy - Interval Scheduling):
 * এটি হুবহু "Non-overlapping Intervals" প্রবলেমের মতোই।
 * ১. বেলুনগুলোকে তাদের `end` পয়েন্ট অনুযায়ী ছোট থেকে বড় সর্ট করব। 
 *    (যে বেলুনটি আগে শেষ হচ্ছে, তাকে ফাটাতে হবে আগে, নইলে সে মিস হয়ে যাবে)।
 * ২. প্রথম বেলুনের `end` পয়েন্ট বরাবর একটি তীর মারব (`current_arrow_pos = intervals[0][1]`)।
 * ৩. এরপরের বেলুনগুলো চেক করব। যদি নতুন বেলুনের `start` বর্তমান তীরের পজিশনের চেয়ে ছোট বা সমান হয় 
 *    (`start <= current_arrow_pos`), তবে এই বেলুনটিও একই তীরে ফেটে যাবে।
 * ৪. কিন্তু যদি `start > current_arrow_pos` হয়, তবে নতুন একটি তীর লাগবে। 
 *    তখন আমরা নতুন বেলুনের `end` বরাবর আরেকটি তীর মারব এবং `arrows` কাউন্ট বাড়াব।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(1)
 */