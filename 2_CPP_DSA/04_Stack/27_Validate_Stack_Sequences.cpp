#include <iostream>
#include <vector>
#include <stack>

using namespace std;


class Solution {
public:
    bool validateStackSequences(vector<int>& pushed, vector<int>& popped) {
        stack<int> st;
        int j = 0; // popped অ্যারের ইনডেক্স
        
        for (int x : pushed) {
            st.push(x);
            
            // যতক্ষণ স্ট্যাকের টপ এবং popped এর এলিমেন্ট মিলে যায়
            while (!st.empty() && st.top() == popped[j]) {
                st.pop();
                j++; // popped এর পরের এলিমেন্ট চেক করব
            }
        }
        
        return st.empty();
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<int> pushed = {1, 2, 3, 4, 5};
    vector<int> popped1 = {4, 5, 3, 2, 1};
    vector<int> popped2 = {4, 3, 5, 1, 2};
    
    cout << "Validate Sequence 1: " << (sol.validateStackSequences(pushed, popped1) ? "True" : "False") << endl; // True
    cout << "Validate Sequence 2: " << (sol.validateStackSequences(pushed, popped2) ? "True" : "False") << endl; // False
    
    return 0;
}


























/*
 * Problem: 946. Validate Stack Sequences (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি অ্যারে দেওয়া আছে: 'pushed' এবং 'popped'।
 * একটি খালি স্ট্যাকে 'pushed' অ্যারের এলিমেন্টগুলো পুশ করার সময়, আমরা কি 'popped' অ্যারের সিকোয়েন্স অনুযায়ী এলিমেন্টগুলো পপ করতে পারব?
 * 
 * Optimal Approach (Simulation with Stack):
 * আমরা একটি স্ট্যাক নিয়ে ঠিক যেভাবে বলা আছে সেভাবে সিমুলেশন (simulation) করব।
 * ১. `pushed` অ্যারের এলিমেন্টগুলো একে একে স্ট্যাকে পুশ করব।
 * ২. প্রতিটি পুশের পর চেক করব: স্ট্যাকের টপ কি `popped` অ্যারের বর্তমান এলিমেন্টের সমান?
 * ৩. যদি সমান হয়, তবে স্ট্যাক থেকে পপ করব এবং `popped` অ্যারের ইনডেক্স সামনে নেব। এই পপিং প্রসেসটি একটি while লুপে চলবে যতক্ষণ সমান থাকে।
 * ৪. শেষে যদি স্ট্যাক সম্পূর্ণ খালি হয়, তবে সিকোয়েন্সটি ভ্যালিড।
 * 
 * Time Complexity: O(n) - প্রতিটি এলিমেন্ট একবার পুশ এবং একবার পপ হয়।
 * Space Complexity: O(n) - স্ট্যাকের জন্য। (O(1) স্পেসেও করা যায় pushed অ্যারেটিকে স্ট্যাক বানিয়ে)।
 */