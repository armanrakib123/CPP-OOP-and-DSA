#include <iostream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;


class Solution {
private:
    void backtrack(int index, string& s, vector<string>& result) {
        if (index == s.length()) {
            result.push_back(s);
            return;
        }
        
        // যদি এটি অক্ষর হয়
        if (isalpha(s[index])) {
            // অপশন ১: Lowercase
            s[index] = tolower(s[index]);
            backtrack(index + 1, s, result);
            
            // অপশন ২: Uppercase
            s[index] = toupper(s[index]);
            backtrack(index + 1, s, result);
        } 
        // যদি সংখ্যা হয়
        else {
            backtrack(index + 1, s, result);
        }
    }

public:
    vector<string> letterCasePermutation(string s) {
        vector<string> result;
        backtrack(0, s, result);
        return result;
    }
};

int main() {
    string s = "a1b2";
    
    Solution sol;
    vector<string> res = sol.letterCasePermutation(s);
    
    cout << "Letter Case Permutations:\n";
    for (string str : res) {
        cout << str << endl;
    }
    // Output: a1b2, a1B2, A1b2, A1B2
    
    return 0;
}




























/*
 * Problem: 784. Letter Case Permutation (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে যেখানে অক্ষর এবং সংখ্যা দুটোই থাকতে পারে।
 * শুধু অক্ষরগুলোর (letters) ক্ষেত্রে আপনি ছোট হাতের (lowercase) বা বড় হাতের (uppercase) করতে পারেন।
 * সম্ভাব্য সবগুলো পারমুটেশন বের করতে হবে।
 * 
 * Optimal Approach (Backtracking / Recursion):
 * ১. `backtrack(index)` ফাংশন ব্যবহার করব। 
 * ২. যদি বর্তমান ক্যারেক্টারটি সংখ্যা (digit) হয়, তবে আমরা কিছুই পরিবর্তন করব না, সোজা পরের ইনডেক্সে চলে যাব।
 * ৩. যদি ক্যারেক্টারটি অক্ষর (letter) হয়, তবে আমাদের কাছে ২টি অপশন:
 *    - তাকে ছোট হাতের (lowercase) করে সামনে এগোনো।
 *    - তাকে বড় হাতের (uppercase) করে সামনে এগোনো।
 * ৪. যখন `index == s.length()` হবে, তখন আমরা স্ট্রিংটিকে রেজাল্টে সেভ করব।
 * 
 * Time Complexity: O(2^L * N) - L হলো স্ট্রিংয়ে অক্ষরের সংখ্যা, N হলো স্ট্রিংয়ের মোট দৈর্ঘ্য।
 * Space Complexity: O(N) - রিকার্সন স্ট্যাক।
 */