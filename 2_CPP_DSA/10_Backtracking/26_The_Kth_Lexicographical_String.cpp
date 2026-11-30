#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Solution {
private:
    string result = "";
    int targetK;
    
    bool backtrack(int n, string& current) {
        // Base case: n দৈর্ঘ্যের স্ট্রিং তৈরি হয়েছে
        if (current.length() == n) {
            targetK--;
            if (targetK == 0) {
                result = current;
                return true; // কাঙ্ক্ষিত স্ট্রিং পাওয়া গেছে, সব রিকার্সন ব্রেক করো
            }
            return false;
        }
        
        for (char c = 'a'; c <= 'c'; c++) {
            // Happy string রুল: পাশাপাশি একই অক্ষর থাকা যাবে না
            if (current.empty() || current.back() != c) {
                current.push_back(c);
                
                if (backtrack(n, current)) {
                    return true;
                }
                
                current.pop_back(); // Backtrack
            }
        }
        
        return false;
    }

public:
    string getHappyString(int n, int k) {
        result = "";
        targetK = k;
        string current = "";
        
        backtrack(n, current);
        
        return result;
    }
};

int main() {
    int n = 3, k = 9;
    
    Solution sol;
    cout << "The " << k << "-th Happy String of length " << n << " is: " << sol.getHappyString(n, k) << endl; 
    // Output: "cab"
    
    return 0;
}




























/*
 * Problem: 1415. The k-th Lexicographical String of All Happy Strings of Length n (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * 'a', 'b', 'c' অক্ষরগুলো ব্যবহার করে `n` দৈর্ঘ্যের "Happy Strings" বানাতে হবে।
 * Happy String মানে হলো পাশাপাশি দুটি অক্ষর একই হতে পারবে না (যেমন "aba" ভ্যালিড, কিন্তু "aab" ইনভ্যালিড)।
 * এই স্ট্রিংগুলোকে অ্যালফাবেটিক্যাল অর্ডারে (Lexicographical) সাজালে `k`-তম স্ট্রিংটি কোনটি হবে?
 * 
 * Optimal Approach (Backtracking):
 * ১. `backtrack()` ফাংশনে আমরা 'a', 'b', 'c' লুপ করব।
 * ২. যদি স্ট্রিং খালি থাকে অথবা শেষের অক্ষরটির সাথে বর্তমান অক্ষর না মিলে, তবেই অক্ষরটি স্ট্রিংয়ে যোগ করব।
 * ৩. যখন স্ট্রিংয়ের দৈর্ঘ্য `n` হবে, তখন `k` কমাব (`k--`)।
 * ৪. যখন `k == 0` হবে, তখন আমরা কাঙ্ক্ষিত স্ট্রিংটি পেয়ে গেছি এবং সেটি `ans` এ সেভ করে রিটার্ন করব।
 * 
 * Time Complexity: O(3 * 2^(N-1)) = O(2^N)
 * Space Complexity: O(N)
 */