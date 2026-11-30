#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<vector<int>> reconstructQueue(vector<vector<int>>& people) {
        // ১. সর্টিং (উচ্চতা বড় থেকে ছোট, k ছোট থেকে বড়)
        sort(people.begin(), people.end(), [](const vector<int>& a, const vector<int>& b) {
            if (a[0] == b[0]) return a[1] < b[1]; // উচ্চতা সমান হলে k ছোটটা আগে
            return a[0] > b[0]; // উচ্চতা বড়টা আগে
        });
        
        vector<vector<int>> result;
        
        // ২. k এর মানকে ইনডেক্স ধরে ইনসার্ট করা
        for (auto& p : people) {
            result.insert(result.begin() + p[1], p);
        }
        
        return result;
    }
};

int main() {
    vector<vector<int>> people = {{7,0}, {4,4}, {7,1}, {5,0}, {6,1}, {5,2}};
    
    Solution sol;
    vector<vector<int>> res = sol.reconstructQueue(people);
    
    cout << "Reconstructed Queue:\n";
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
 * কিছু লোকের অ্যারে দেওয়া আছে। প্রত্যেকে `[h, k]` ফরমেটে।
 * `h` হলো তার উচ্চতা, আর `k` হলো তার সামনে তার চেয়ে বেশি বা সমান উচ্চতার কতজন লোক আছে।
 * তাদের সঠিক সিরিয়ালে লাইনে দাঁড় করাতে হবে।
 * 
 * Optimal Approach (Greedy - Sort & Insert):
 * ১. প্রথমে আমরা উচ্চতা `h` অনুযায়ী বড় থেকে ছোট (Descending) সর্ট করব। 
 *    যদি দুজনের উচ্চতা সমান হয়, তবে `k` এর মান অনুযায়ী ছোট থেকে বড় (Ascending) সর্ট করব।
 * ২. এরপর একে একে লোকগুলোকে নেব এবং তাদের `k` এর মানকে ইনডেক্স ধরে `result` লিস্টে ইনসার্ট করব।
 * ৩. কেন এটি কাজ করে?
 *    কারণ আমরা লম্বা লোকগুলোকে আগে জায়গা দিচ্ছি। এরপর যখন খাটো কেউ এসে তার `k` অনুযায়ী 
 *    লাইনে ঢুকবে, সে লম্বা লোকগুলোর সিরিয়াল নষ্ট করবে না (কারণ লম্বা লোকদের কাছে খাটো লোকের কোনো মূল্য নেই, তারা শুধু তাদের চেয়ে লম্বা বা সমান লোককেই গুনেছে)।
 * 
 * Time Complexity: O(N^2) - সর্টিং O(N log N) এবং ভেক্টরে N বার ইনসার্ট করা O(N^2)।
 * Space Complexity: O(N) - রেজাল্ট অ্যারের জন্য।
 */