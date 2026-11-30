#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;


class Solution {
private:
    static bool compare(const string& log1, const string& log2) {
        // প্রথম স্পেস এর পজিশন বের করে id এবং content আলাদা করা
        int space1 = log1.find(' ');
        string id1 = log1.substr(0, space1);
        string content1 = log1.substr(space1 + 1);
        bool isDigit1 = isdigit(content1[0]);
        
        int space2 = log2.find(' ');
        string id2 = log2.substr(0, space2);
        string content2 = log2.substr(space2 + 1);
        bool isDigit2 = isdigit(content2[0]);
        
        // রুল ১: Letter-logs আগে আসবে Digit-logs এর
        if (!isDigit1 && isDigit2) {
            return true;
        }
        if (isDigit1 && !isDigit2) {
            return false;
        }
        
        // রুল ২: যদি দুটিই Letter-log হয়
        if (!isDigit1 && !isDigit2) {
            if (content1 == content2) {
                return id1 < id2; // কন্টেন্ট সমান হলে আইডি দিয়ে তুলনা
            }
            return content1 < content2; // কন্টেন্ট দিয়ে তুলনা
        }
        
        // রুল ৩: যদি দুটিই Digit-log হয়, তবে false রিটার্ন করো 
        // (কারণ stable_sort তাদের অরিজিনাল অর্ডার ঠিক রাখবে)
        return false;
    }

public:
    vector<string> reorderLogFiles(vector<string>& logs) {
        stable_sort(logs.begin(), logs.end(), compare);
        return logs;
    }
};

int main() {
    vector<string> logs = {
        "dig1 8 1 5 1", 
        "let1 art can", 
        "dig2 3 6", 
        "let2 own kit dig", 
        "let3 art zero"
    };
    
    Solution sol;
    vector<string> res = sol.reorderLogFiles(logs);
    
    cout << "Reordered Logs:\n";
    for (string log : res) {
        cout << log << endl;
    }
    /* Output:
       let1 art can
       let3 art zero
       let2 own kit dig
       dig1 8 1 5 1
       dig2 3 6
    */
    
    return 0;
}





























/*
 * Problem: 937. Reorder Data in Log Files (LeetCode Medium) - **FAANG String Custom Sorting**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু লগের (logs) তালিকা দেওয়া আছে। প্রতিটি লগে প্রথম শব্দটি হলো একটি `identifier` (id)।
 * লগের দুই ধরন আছে:
 * ১. Letter-logs: আইডির পর সব শব্দ ইংরেজি অক্ষরে লেখা।
 * ২. Digit-logs: আইডির পর সব শব্দ সংখ্যায় (digits) লেখা।
 * 
 * সর্ট করার নিয়ম:
 * - Letter-logs গুলোকে সব Digit-logs এর আগে রাখতে হবে।
 * - Letter-logs গুলোকে তাদের কন্টেন্ট (আইডি বাদে বাকি অংশ) অনুযায়ী লেক্সিকোগ্রাফিক্যালি (অ্যালফাবেটিক্যালি) সর্ট করতে হবে।
 * - যদি দুটি Letter-logs এর কন্টেন্ট একই হয়, তবে তাদের আইডি অনুযায়ী সর্ট করতে হবে।
 * - Digit-logs গুলো তাদের অরিজিনাল সিরিয়ালে (relative order) থাকবে।
 * 
 * Optimal Approach (Custom Sort using `stable_sort`):
 * ১. C++ এর `stable_sort` ব্যবহার করব, কারণ এটি ডুপ্লিকেট মানের অরিজিনাল অর্ডার ঠিক রাখে (যা Digit-logs এর জন্য দরকার)।
 * ২. কাস্টম কম্পারেটরে আমরা স্ট্রিং থেকে `id` এবং `content` আলাদা (split) করব।
 * ৩. এরপর লজিক অনুযায়ী রিটার্ন করব।
 * 
 * Time Complexity: O(N log N * L) - L হলো স্ট্রিংয়ের ম্যাক্স লেন্থ।
 * Space Complexity: O(log N) - `stable_sort` এর ইন্টারনাল স্পেস।
 */