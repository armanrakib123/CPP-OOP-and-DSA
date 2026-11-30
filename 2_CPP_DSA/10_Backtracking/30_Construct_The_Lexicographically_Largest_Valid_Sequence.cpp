#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    bool backtrack(int index, vector<int>& res, vector<bool>& used, int n) {
        // Base case: যদি অ্যারের শেষ পর্যন্ত পৌঁছানো যায়
        if (index == res.size()) {
            return true;
        }
        
        // যদি এই ইনডেক্সে আগে থেকেই সংখ্যা বসানো থাকে
        if (res[index] != 0) {
            return backtrack(index + 1, res, used, n);
        }
        
        // বড় থেকে ছোট সংখ্যা বসানোর চেষ্টা (Largest sequence এর জন্য)
        for (int i = n; i >= 1; i--) {
            if (used[i]) continue; // আগে ব্যবহার করা থাকলে স্কিপ
            
            if (i == 1) { // 1 শুধু একবার বসে
                res[index] = 1;
                used[1] = true;
                
                if (backtrack(index + 1, res, used, n)) return true; // সলভ হলে ব্রেক
                
                // Backtrack
                res[index] = 0;
                used[1] = false;
            } 
            else {
                // অন্য সংখ্যার ক্ষেত্রে পরের পজিশন চেক করা
                int nextIndex = index + i;
                if (nextIndex < res.size() && res[nextIndex] == 0) {
                    res[index] = i;
                    res[nextIndex] = i;
                    used[i] = true;
                    
                    if (backtrack(index + 1, res, used, n)) return true;
                    
                    // Backtrack
                    res[index] = 0;
                    res[nextIndex] = 0;
                    used[i] = false;
                }
            }
        }
        
        return false; // কোনোভাবেই সলভ করা যায়নি
    }

public:
    vector<int> constructDistancedSequence(int n) {
        vector<int> res(2 * n - 1, 0);
        vector<bool> used(n + 1, false);
        
        backtrack(0, res, used, n);
        
        return res;
    }
};

int main() {
    int n = 3;
    
    Solution sol;
    vector<int> res = sol.constructDistancedSequence(n);
    
    cout << "Lexicographically Largest Valid Sequence (n=" << n << "):\n[ ";
    for (int x : res) {
        cout << x << " ";
    }
    cout << "]\n";
    // Output: [ 3 1 2 3 2 ]
    
    return 0;
}


























/*
 * Problem: 1718. Construct the Lexicographically Largest Valid Sequence (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * 1 থেকে `n` পর্যন্ত সংখ্যাগুলো ব্যবহার করে একটি সিকোয়েন্স বানাতে হবে।
 * শর্ত:
 * - 1 শুধু একবার বসবে।
 * - বাকি সবগুলো সংখ্যা (2 থেকে n) ঠিক দুইবার বসবে এবং তাদের মাঝে ঠিক তাদের মানের সমান গ্যাপ থাকবে।
 *   (যেমন: 3 বসালে পরের 3 বসবে ঠিক 3 ঘর পরে)।
 * - সিকোয়েন্সটি Lexicographically Largest (সবচেয়ে বড়) হতে হবে।
 * 
 * Optimal Approach (Backtracking with Pruning):
 * ১. সিকোয়েন্সের সাইজ হবে `2*n - 1`। আমরা একটি ফাঁকা (0) `result` অ্যারে নেব।
 * ২. "Largest" পাওয়ার জন্য আমরা লুপটি `n` থেকে 1 এর দিকে (বড় থেকে ছোট) চালাব।
 * ৩. `backtrack(index)` ফাংশনে যদি বর্তমান `index` এ আগে থেকেই সংখ্যা বসানো থাকে, তবে পরের ইনডেক্সে যাব।
 * ৪. 1 বসানোর ক্ষেত্রে শুধু ওই ইনডেক্সেই বসবে। 
 * ৫. অন্য সংখ্যার ক্ষেত্রে চেক করব: `result[index]` এবং `result[index + num]` দুটোই ফাঁকা (0) আছে কিনা।
 * ৬. যদি থাকে, তবে দুজায়গায় সংখ্যাটি বসিয়ে `backtrack(index + 1)` কল করব।
 * ৭. প্রথম যে সলিউশনটি পাওয়া যাবে সেটিই সবচেয়ে বড় হবে (কারণ লুপটি বড় থেকে ছোট চলছে), তাই সাথে সাথে ট্রু (true) রিটার্ন করে রিকার্সন বন্ধ করে দেব।
 * 
 * Time Complexity: O(N!) - প্র্যাকটিক্যালি অনেক কম, কারণ Pruning খুব ফাস্ট কাজ করে।
 * Space Complexity: O(N)
 */