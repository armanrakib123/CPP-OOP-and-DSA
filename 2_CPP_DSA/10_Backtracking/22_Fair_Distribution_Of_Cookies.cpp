#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <climits>

using namespace std;


class Solution {
private:
    int minUnfairness = INT_MAX;

    void backtrack(int cookieIdx, vector<int>& cookies, vector<int>& children, int k) {
        // Base case: সবগুলো কুকিজ দেওয়া শেষ
        if (cookieIdx == cookies.size()) {
            int currentMax = 0;
            for (int val : children) {
                currentMax = max(currentMax, val);
            }
            minUnfairness = min(minUnfairness, currentMax);
            return;
        }
        
        // প্রতিটি কুকিজ k জনের যেকোনো একজনকে দেওয়া যায়
        for (int i = 0; i < k; i++) {
            // Pruning: যদি বর্তমান বাচ্চার কুকিজ ইতিমধ্যেই minUnfairness এর চেয়ে বেশি হয়ে যায়, তবে ব্রেক করো
            if (children[i] + cookies[cookieIdx] >= minUnfairness) {
                continue;
            }
            
            children[i] += cookies[cookieIdx];
            
            backtrack(cookieIdx + 1, cookies, children, k);
            
            children[i] -= cookies[cookieIdx]; // Backtrack
            
            // Optimization: যদি প্রথম বাচ্চাকে ০ দেওয়া হয়, তবে পরের বাচ্চাকেও ০ দেওয়ার দরকার নেই (Symmetry breaking)
            if (children[i] == 0) break;
        }
    }

public:
    int distributeCookies(vector<int>& cookies, int k) {
        minUnfairness = INT_MAX;
        vector<int> children(k, 0);
        
        // বড় কুকিজগুলো আগে ভাগ করলে প্রুনিং ভালো কাজ করে
        sort(cookies.rbegin(), cookies.rend());
        
        backtrack(0, cookies, children, k);
        return minUnfairness;
    }
};

int main() {
    vector<int> cookies = {8, 15, 10, 20, 8};
    int k = 2;
    
    Solution sol;
    cout << "Min Unfairness: " << sol.distributeCookies(cookies, k) << endl; 
    // Output: 31
    
    return 0;
}



























/*
 * Problem: 2305. Fair Distribution of Cookies (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু ব্যাগের কুকিজ (cookies) দেওয়া আছে। এগুলোকে `k` জন বাচ্চার মধ্যে ভাগ করে দিতে হবে।
 * 'Unfairness' বা বৈষম্য বলতে বোঝায়, যে বাচ্চা সবচেয়ে বেশি কুকিজ পেয়েছে তার মোট কুকিজের পরিমাণ।
 * আমাদের কাজ হলো এমনভাবে ভাগ করে দেওয়া যেন এই 'Unfairness' সবচেয়ে কম (Minimize) হয়।
 * 
 * Optimal Approach (Backtracking):
 * ১. একটি `children` অ্যারে নেব (সাইজ `k`), যা প্রতিটি বাচ্চার বর্তমান কুকিজের যোগফল ট্র্যাক করবে।
 * ২. `backtrack(cookie_idx)` ফাংশন ব্যবহার করব। প্রতিটি কুকিজকে আমরা `k` জন বাচ্চার যেকোনো একজনকে দিতে পারি।
 * ৩. কুকিজ দেওয়ার পর `backtrack(cookie_idx + 1)` কল করব।
 * ৪. যখন সবগুলো কুকিজ দেওয়া শেষ হবে, তখন `children` অ্যারের ম্যাক্সিমাম মানটি বের করব।
 * ৫. সব ভাগের অপশন চেক করে সবচেয়ে ছোট ম্যাক্সিমাম মানটি `ans` এ সেভ করব।
 * 
 * Pruning (Optimization):
 * যদি কোনো বাচ্চার বর্তমান কুকিজ সংখ্যা আগে থেকে পাওয়া `ans` (ন্যূনতম বৈষম্য) এর চেয়ে বেশি হয়ে যায়, 
 * তবে ওই পথে আর এগোব না, কারণ ওই পথ কখনো আর অপ্টিমাল হতে পারবে না।
 * 
 * Time Complexity: O(k^N) - N হলো কুকিজ ব্যাগের সংখ্যা।
 * Space Complexity: O(k + N)
 */