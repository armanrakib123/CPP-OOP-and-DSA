#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
private:
    void backtrack(int index, string path, long currentVal, long prevOperand, 
                   string& num, int target, vector<string>& result) {
        
        // Base case: পুরো স্ট্রিং প্রসেস করা শেষ
        if (index == num.length()) {
            if (currentVal == target) {
                result.push_back(path);
            }
            return;
        }
        
        long val = 0;
        string valStr = "";
        
        for (int i = index; i < num.length(); i++) {
            // লিডিং জিরো হ্যান্ডেলিং
            if (i != index && num[index] == '0') break;
            
            valStr += num[i];
            val = val * 10 + (num[i] - '0');
            
            if (index == 0) {
                // প্রথম ডিজিট হলে কোনো অপারেটর বসবে না
                backtrack(i + 1, path + valStr, val, val, num, target, result);
            } else {
                // '+' অপারেটর
                backtrack(i + 1, path + "+" + valStr, currentVal + val, val, num, target, result);
                
                // '-' অপারেটর
                backtrack(i + 1, path + "-" + valStr, currentVal - val, -val, num, target, result);
                
                // '*' অপারেটর (BODMAS রুল)
                backtrack(i + 1, path + "*" + valStr, currentVal - prevOperand + (prevOperand * val), 
                          prevOperand * val, num, target, result);
            }
        }
    }

public:
    vector<string> addOperators(string num, int target) {
        vector<string> result;
        if (num.empty()) return result;
        
        backtrack(0, "", 0, 0, num, target, result);
        return result;
    }
};

int main() {
    string num = "123";
    int target = 6;
    
    Solution sol;
    vector<string> res = sol.addOperators(num, target);
    
    cout << "Expressions evaluating to " << target << ":\n";
    for (string exp : res) {
        cout << exp << endl;
    }
    // Output: 1+2+3, 1*2*3
    
    return 0;
}























/*
 * Problem: 282. Expression Add Operators (LeetCode Hard) - **FAANG Advanced Backtracking**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং (সংখ্যা) `num` এবং একটি টার্গেট ভ্যালু `target` দেওয়া আছে।
 * ডিজিটগুলোর মাঝে '+', '-', বা '*' চিহ্ন বসিয়ে এমন সব এক্সপ্রেশন তৈরি করতে হবে যার মান `target` এর সমান হয়।
 * 
 * Optimal Approach (Backtracking):
 * ১. `backtrack(index, path, currentVal, prevOperand)` ফাংশন ব্যবহার করব।
 * ২. আমরা একটি লুপ চালিয়ে 1 থেকে বাকি সব ডিজিট নিয়ে সংখ্যা বানানোর চেষ্টা করব। 
 * ৩. লিডিং জিরো (Leading Zero) স্কিপ করব (যেমন "05" নেওয়া যাবে না, শুধু "0" নেওয়া যাবে)।
 * ৪. প্রথম ডিজিটের ক্ষেত্রে কোনো অপারেটর বসবে না।
 * ৫. বাকিগুলোর ক্ষেত্রে আমরা ৩টি অপারেটর চেক করব:
 *    - `+`: `currentVal + val`
 *    - `-`: `currentVal - val`
 *    - `*`: এটি একটু ট্রিকি! গুণের কাজ আগে হয় (BODMAS)। 
 *           তাই আগের যোগ/বিয়োগের মানকে বাতিল করে শুধু গুণের মান বসাতে হবে। 
 *           `currentVal - prevOperand + (prevOperand * val)`। 
 *           (উদাহরণ: 2 + 3 * 2 এ, আগে 2+3=5 হয়েছিল। এখন 5 - 3 + (3 * 2) = 8 হবে)।
 * 
 * Time Complexity: O(4^N) - প্রতিটি ডিজিটের মাঝে ৪টি অপশন (+, -, *, বা কিছু না বসানো)।
 * Space Complexity: O(N) - রিকার্সন স্ট্যাক।
 */