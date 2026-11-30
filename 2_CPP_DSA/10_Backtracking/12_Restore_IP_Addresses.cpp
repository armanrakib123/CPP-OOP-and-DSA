#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Solution {
private:
    void backtrack(int start, string& s, vector<string>& currentParts, vector<string>& result) {
        if (currentParts.size() == 4) {
            // যদি ৪ পার্ট হয়ে যায় এবং স্ট্রিং শেষ হয়ে যায়
            if (start == s.length()) {
                string ip = currentParts[0] + "." + currentParts[1] + "." + currentParts[2] + "." + currentParts[3];
                result.push_back(ip);
            }
            return;
        }
        
        // প্রতিটি পার্টে ১, ২, অথবা ৩টি ডিজিট থাকতে পারে
        for (int len = 1; len <= 3; len++) {
            // স্ট্রিংয়ের বাইরে যেন না যায়
            if (start + len > s.length()) break;
            
            string part = s.substr(start, len);
            
            // লিডিং জিরো চেক ("0" ভ্যালিড, কিন্তু "01" বা "00" ইনভ্যালিড)
            if (part.length() > 1 && part[0] == '0') continue;
            
            // 255 এর লিমিট চেক
            int val = stoi(part);
            if (val > 255) continue;
            
            currentParts.push_back(part);
            
            backtrack(start + len, s, currentParts, result);
            
            currentParts.pop_back(); // Backtrack
        }
    }

public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> result;
        vector<string> currentParts;
        
        // IP অ্যাড্রেসের দৈর্ঘ্য 4 থেকে 12 এর মধ্যে হতে হবে
        if (s.length() < 4 || s.length() > 12) return result;
        
        backtrack(0, s, currentParts, result);
        return result;
    }
};

int main() {
    string s = "25525511135";
    
    Solution sol;
    vector<string> res = sol.restoreIpAddresses(s);
    
    cout << "Valid IP Addresses:\n";
    for (string ip : res) {
        cout << ip << endl;
    }
    // Output: 255.255.11.135, 255.255.111.35
    
    return 0;
}


























/*
 * Problem: 93. Restore IP Addresses (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ডিজিট স্ট্রিং দেওয়া আছে। এর মধ্যে ডট (.) বসিয়ে সম্ভাব্য সব ভ্যালিড IPv4 অ্যাড্রেস বের করতে হবে।
 * ভ্যালিড IP এর শর্ত:
 * ১. ঠিক ৪টি পার্ট থাকতে হবে।
 * ২. প্রতিটি পার্টের মান 0 থেকে 255 এর মধ্যে হতে হবে।
 * ৩. লিডিং জিরো (Leading Zero) থাকা যাবে না (যেমন "01" ইনভ্যালিড, কিন্তু শুধু "0" ভ্যালিড)।
 * 
 * Optimal Approach (Backtracking):
 * ১. `backtrack(start, parts)` ফাংশন ব্যবহার করব।
 * ২. Base Case: যদি ৪টি পার্ট তৈরি হয়ে যায় এবং `start == s.length()` হয়, তবে তা ভ্যালিড IP।
 * ৩. যদি ৪টি পার্ট হয়ে যায় কিন্তু স্ট্রিংয়ে আরও ডিজিট বাকি থাকে, তবে তা ইনভ্যালিড (রিটার্ন)।
 * ৪. আমরা ১ থেকে ৩ লেন্থের সাবস্ট্রিং নেওয়ার চেষ্টা করব।
 * ৫. লিডিং জিরো এবং ২৫৫ এর লিমিট চেক করব।
 * 
 * Time Complexity: O(3^4) বা O(1) - কারণ একটি IP এর সর্বোচ্চ ৪টি পার্ট এবং প্রতি পার্টে সর্বোচ্চ ৩টি ডিজিট থাকতে পারে।
 * Space Complexity: O(1) - স্ট্রিং স্টোর করা বাদে রিকার্সন স্ট্যাক সর্বোচ্চ ৪ লেভেল গভীর হবে।
 */