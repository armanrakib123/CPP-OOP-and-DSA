#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();
        vector<int> answer(n, 0); // শুরুতে সব 0 দিয়ে ইনিশিয়ালাইজ করা
        stack<int> st; // ইনডেক্স সেভ রাখার জন্য স্ট্যাক
        
        for (int i = 0; i < n; i++) {
            // যতক্ষণ স্ট্যাক খালি নয় এবং বর্তমান তাপমাত্রা স্ট্যাকের টপের তাপমাত্রার চেয়ে বেশি
            while (!st.empty() && temperatures[i] > temperatures[st.top()]) {
                int prevIndex = st.top();
                st.pop();
                
                // পার্থক্যই হলো কতদিন পর উষ্ণ দিন আসবে
                answer[prevIndex] = i - prevIndex; 
            }
            
            // বর্তমান ইনডেক্স পুশ করা
            st.push(i);
        }
        
        // স্ট্যাকে যে ইনডেক্সগুলো থেকে যাবে, তাদের জন্য কোনো উষ্ণ দিন নেই। (যা আগে থেকেই 0 করা আছে)।
        return answer;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<int> temps = {73, 74, 75, 71, 69, 72, 76, 73};
    vector<int> result = sol.dailyTemperatures(temps);
    
    cout << "Wait days: [ ";
    for (int days : result) {
        cout << days << " ";
    }
    cout << "]" << endl;
    // Output: [ 1 1 4 2 1 1 0 0 ]
    
    return 0;
}



























/*
 * Problem: 739. Daily Temperatures (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * প্রতিদিনের তাপমাত্রার একটি অ্যারে দেওয়া আছে। 
 * প্রতিটি দিনের জন্য আমাদের বের করতে হবে, কত দিন পর একটি উষ্ণতর (উষ্ণ বা বেশি) তাপমাত্রার দিন আসবে।
 * 
 * Optimal Approach (Monotonic Decreasing Stack):
 * এটি Monotonic Stack এর একটি ক্ল্যাসিক সমস্যা। 
 * আমরা স্ট্যাকে ইনডেক্স (index) সেভ রাখব।
 * স্ট্যাকটি এমনভাবে মেইনটেইন করব যেন ওপরের দিকে সবসময় ছোট তাপমাত্রার ইনডেক্স থাকে।
 * যখন আমরা কোনো নতুন তাপমাত্রা পাই যা স্ট্যাকের টপের তাপমাত্রার চেয়ে বড়, 
 * তার মানে হলো স্ট্যাকের টপে থাকা দিনটির জন্য আমরা উষ্ণতর দিন পেয়ে গেছি।
 * তখন আমরা স্ট্যাক থেকে ওই ইনডেক্স পপ করব এবং বর্তমান ইনডেক্স - পপ করা ইনডেক্স করে রেজাল্ট অ্যারেতে বসাব।
 * 
 * Time Complexity: O(n) - প্রতিটি ইনডেক্স স্ট্যাকে সর্বোচ্চ একবার পুশ এবং একবার পপ হয়।
 * Space Complexity: O(n) - স্ট্যাকের জন্য।
 */