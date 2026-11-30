#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();
        vector<int> result(n, -1); // শুরুতে সব -1
        stack<int> st; // ইনডেক্স সেভ রাখার জন্য
        
        // 2*n বার লুপ চালাচ্ছি Circular ইফেক্টের জন্য
        for (int i = 0; i < 2 * n; i++) {
            int currentIndex = i % n; // আসল ইনডেক্স
            
            // যদি বর্তমান ভ্যালু স্ট্যাকের টপের ভ্যালুর চেয়ে বড় হয়
            while (!st.empty() && nums[st.top()] < nums[currentIndex]) {
                int prevIndex = st.top();
                st.pop();
                
                // আগের ইনডেক্সের জন্য Next Greater হলো বর্তমান ভ্যালু
                result[prevIndex] = nums[currentIndex];
            }
            
            // শুধুমাত্র প্রথমবার (0 থেকে n-1) ঘোরার সময় ইনডেক্স পুশ করব
            // কারণ দ্বিতীয়বার ঘোরার সময় আমরা শুধু Next Greater খুঁজছি, নতুন করে পুশ করার দরকার নেই
            if (i < n) {
                st.push(currentIndex);
            }
        }
        
        return result;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<int> nums = {1, 2, 1};
    vector<int> result = sol.nextGreaterElements(nums);
    
    cout << "Next Greater Elements II: [ ";
    for (int res : result) cout << res << " ";
    cout << "]" << endl;
    // Output: [ 2 -1 2 ]
    
    return 0;
}




























/*
 * Problem: 503. Next Greater Element II (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আগের সমস্যাটির (Next Greater Element I) মতোই, তবে এখানে অ্যারেটি একটি Circular Array।
 * অর্থাৎ অ্যারের শেষের এলিমেন্টের Next Greater খুঁজতে আমরা আবার প্রথম থেকে খুঁজতে পারব।
 * 
 * Optimal Approach (Monotonic Stack + Circular Logic):
 * Circular Array এর সমস্যা সমাধানের সবচেয়ে সহজ উপায় হলো অ্যারেকে মনে মনে দ্বিগুণ (Double) করে নেওয়া।
 * অর্থাৎ n সাইজের অ্যারের ওপর লুপ চালাব 2 * n বার (0 থেকে 2*n - 1)।
 * বর্তমান ইনডেক্স পেতে আমরা i % n ব্যবহার করব।
 * একটি Decreasing Stack ব্যবহার করব। স্ট্যাকে ইনডেক্স সেভ রাখব।
 * যখন বর্তমান ভ্যালু স্ট্যাকের টপের ভ্যালুর চেয়ে বড় হবে, তখন আমরা টপের জন্য Next Greater পেয়ে গেছি।
 * 
 * Time Complexity: O(n) - কারণ লুপ 2*n বার চলবে, যা O(n)।
 * Space Complexity: O(n) - স্ট্যাক এবং রেজাল্ট অ্যারের জন্য।
 */