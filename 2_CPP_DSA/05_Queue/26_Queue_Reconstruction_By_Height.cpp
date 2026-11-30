#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
private:
    static bool compare(vector<int>& a, vector<int>& b) {
        if (a[0] == b[0]) {
            return a[1] < b[1]; // উচ্চতা সমান হলে k ছোটটি আগে
        }
        return a[0] > b[0]; // উচ্চতা বড়টি আগে
    }

public:
    vector<vector<int>> reconstructQueue(vector<vector<int>>& people) {
        // Step 1: Sort people based on height and k
        sort(people.begin(), people.end(), compare);
        
        vector<vector<int>> result;
        
        // Step 2: Insert into vector at k-th index
        for (auto& person : people) {
            result.insert(result.begin() + person[1], person);
        }
        
        return result;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> people = {{7,0},{4,4},{7,1},{5,0},{6,1},{5,2}};
    vector<vector<int>> res = sol.reconstructQueue(people);
    
    cout << "Reconstructed Queue: " << endl;
    for (auto& p : res) {
        cout << "[" << p[0] << ", " << p[1] << "] ";
    }
    cout << endl;
    // Output: [5, 0] [7, 0] [5, 2] [6, 1] [4, 4] [7, 1]
    
    return 0;
}






















/*
 * Problem: 406. Queue Reconstruction by Height (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু মানুষের এক জোড়া মান দেওয়া আছে: (h, k), যেখানে h হলো উচ্চতা এবং k হলো এই ব্যক্তির সামনে কতজন সমান বা বেশি উচ্চতার মানুষ দাঁড়াবে।
 * আমাদের লাইনটি নতুন করে সাজাতে হবে যেন সবাই সঠিক নিয়মে দাঁড়ায়।
 * 
 * Optimal Approach (Greedy + Sorting):
 * ১. প্রথমে উচ্চতা অনুযায়ী বড় থেকে ছোট ক্রমানুসারে সাজাব। 
 *    যদি দু'জনের উচ্চতা সমান হয়, তবে যার k মান ছোট, সে আগে আসবে।
 *    (h desc, k asc)
 * ২. এরপর একে একে রেজাল্ট ভেক্টরের k-তম পজিশনে (ইনডেক্স) ইনসার্ট করব।
 *    যেহেতু আমরা বড় উচ্চতার মানুষদের আগে ইনসার্ট করছি, তাই পরে যে ছোট মানুষটি আসবে সে তার k মান অনুযায়ী ইনডেক্সে বসলে বড় মানুষদের সংখ্যার কোনো পরিবর্তন হবে না (কারণ ছোট মানুষ বড় মানুষের k এর হিসেবে কোনো প্রভাব ফেলে না)।
 * 
 * Time Complexity: O(N^2) - ভেক্টরে ইনসার্ট করার জন্য। (N log N sorting + N^2 insertion)
 * Space Complexity: O(N) - আউটপুট অ্যারের জন্য।
 */