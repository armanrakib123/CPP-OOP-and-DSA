#include <iostream>
#include <vector>
#include <stack>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> nextGreaterMap;
        stack<int> st; // এখানে ইনডেক্স না রেখে সরাসরি ভ্যালু রাখলেই হবে
        
        // nums2 এর জন্য Next Greater Element বের করা
        for (int num : nums2) {
            // যতক্ষণ স্ট্যাকের টপ এলিমেন্ট বর্তমান নাম্বারের চেয়ে ছোট
            while (!st.empty() && st.top() < num) {
                int smallerElement = st.top();
                st.pop();
                
                // smallerElement এর Next Greater হলো বর্তমান num
                nextGreaterMap[smallerElement] = num;
            }
            // বর্তমান নাম্বারটি স্ট্যাকে পুশ করি
            st.push(num);
        }
        
        // স্ট্যাকে থেকে যাওয়া এলিমেন্টগুলোর কোনো Next Greater নেই, তাই -1
        while (!st.empty()) {
            nextGreaterMap[st.top()] = -1;
            st.pop();
        }
        
        // nums1 এর জন্য উত্তর তৈরি করা
        vector<int> result;
        for (int num : nums1) {
            result.push_back(nextGreaterMap[num]);
        }
        
        return result;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<int> nums1 = {4, 1, 2};
    vector<int> nums2 = {1, 3, 4, 2};
    vector<int> result = sol.nextGreaterElement(nums1, nums2);
    
    cout << "Next Greater Elements: [ ";
    for (int res : result) {
        cout << res << " ";
    }
    cout << "]" << endl;
    // Output: [ -1 3 -1 ]
    
    return 0;
}




























/*
 * Problem: 496. Next Greater Element I (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি অ্যারে nums1 এবং nums2 দেওয়া আছে (যেখানে nums1 হলো nums2 এর সাবসেট)।
 * nums1 এর প্রতিটি এলিমেন্টের জন্য, nums2 তে তার ঠিক ডানদিকের বড় এলিমেন্টটি (Next Greater Element) খুঁজে বের করতে হবে।
 * যদি না থাকে তবে -1 বসবে।
 * 
 * Optimal Approach (Monotonic Stack + Hash Map):
 * ১. প্রথমে আমরা শুধু nums2 নিয়ে কাজ করব।
 * ২. একটি Decreasing Stack ব্যবহার করে nums2 এর প্রতিটি এলিমেন্টের জন্য তার Next Greater Element বের করব (ঠিক Daily Temperatures এর মতো)।
 * ৩. এরপর একটি Hash Map এ সেই সম্পর্কগুলো সেভ রাখব (Map[element] = nextGreaterElement)।
 * ৪. সবশেষে nums1 এর ওপর লুপ চালিয়ে Hash Map থেকে খুব সহজেই O(1) টাইমে উত্তরগুলো বের করে ফেলব।
 * 
 * Time Complexity: O(N + M) - যেখানে N এবং M হলো অ্যারে দুটির সাইজ।
 * Space Complexity: O(N) - স্ট্যাক এবং ম্যাপের জন্য।
 */