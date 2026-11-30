#include <iostream>
#include <vector>

using namespace std;


class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int total_gas = 0;
        int total_cost = 0;
        int current_gas = 0;
        int start_station = 0;
        
        for (int i = 0; i < gas.size(); i++) {
            total_gas += gas[i];
            total_cost += cost[i];
            
            current_gas += gas[i] - cost[i];
            
            // যদি গাড়ি থেমে যায় (গ্যাস নেগেটিভ হয়)
            if (current_gas < 0) {
                // তার মানে আগের কোনো স্টেশন থেকেই এখানে আসা যেত না।
                // তাই নতুন যাত্রা পরের স্টেশন থেকে শুরু করতে হবে।
                start_station = i + 1;
                current_gas = 0; 
            }
        }
        
        // যদি মোট গ্যাস মোট খরচের চেয়ে কম হয়, তবে কোনোভাবেই সম্ভব না
        if (total_gas < total_cost) {
            return -1;
        }
        
        return start_station;
    }
};

int main() {
    vector<int> gas = {1, 2, 3, 4, 5};
    vector<int> cost = {3, 4, 5, 1, 2};
    
    Solution sol;
    cout << "Starting Station: " << sol.canCompleteCircuit(gas, cost) << endl; 
    // Output: 3 (Index 3 মানে 4 নাম্বার স্টেশন, যেখানে গ্যাস 4 আছে)
    
    return 0;
}























/*
 * Problem: 134. Gas Station (LeetCode Medium) - **FAANG Circular Tour**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বৃত্তাকার (circular) পথে কিছু গ্যাস স্টেশন আছে। 
 * `gas[i]` হলো i-তম স্টেশনে থাকা গ্যাসের পরিমাণ। `cost[i]` হলো i-তম থেকে (i+1)-তম স্টেশনে যাওয়ার খরচ।
 * আপনার গাড়ির ট্যাঙ্ক শুরুতে খালি। কোন স্টেশন থেকে যাত্রা শুরু করলে আপনি পুরো বৃত্তটি ঘুরে আবার সেখানে ফিরে আসতে পারবেন?
 * (সলিউশন থাকলে ইউনিক হবে)।
 * 
 * Optimal Approach (Greedy):
 * ১. প্রথমে চেক করব মোট গ্যাস মোট খরচের চেয়ে বেশি কিনা (`total_gas >= total_cost`)।
 *    যদি কম হয়, তবে কোনোভাবেই পুরো পথ ঘোরা সম্ভব নয়। রিটার্ন -1।
 * ২. যদি সম্ভব হয়, তবে আমরা 0-তম স্টেশন থেকে যাত্রা শুরু করব (`start = 0`, `current_gas = 0`)।
 * ৩. প্রতি স্টেশনে গিয়ে `current_gas += gas[i] - cost[i]` করব।
 * ৪. যদি কোনো এক সময় `current_gas < 0` হয়ে যায়, তার মানে হলো: 
 *    আমরা `start` থেকে শুরু করে বর্তমান `i` পর্যন্ত আসতে পেরেছি, কিন্তু `i` থেকে `i+1` এ যেতে পারিনি। 
 *    এর অর্থ হলো, `start` এবং `i` এর মাঝের কোনো স্টেশন থেকেই `i+1` এ যাওয়া সম্ভব নয়! 
 *    তাই আমরা আমাদের নতুন যাত্রা শুরু করব `start = i + 1` থেকে এবং `current_gas = 0` করে দেব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */