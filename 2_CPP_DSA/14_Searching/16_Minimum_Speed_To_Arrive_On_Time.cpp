#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;


class Solution {
private:
    bool canArrive(vector<int>& dist, double hour, int speed) {
        double total_time = 0.0;
        
        for (int i = 0; i < dist.size() - 1; i++) {
            total_time += ceil((double)dist[i] / speed);
        }
        
        total_time += (double)dist.back() / speed;
        
        return total_time <= hour;
    }

public:
    int minSpeedOnTime(vector<int>& dist, double hour) {

        if (dist.size() - 1 >= hour) return -1;
        
        int left = 1;
        int right = 1e7;
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (canArrive(dist, hour, mid)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        
        return left;
    }
};

int main() {
    vector<int> dist = {1, 3, 2};
    double hour = 6.0;
    
    Solution sol;
    cout << "Minimum Speed: " << sol.minSpeedOnTime(dist, hour) << endl; 
    // Output: 1
    
    double hour2 = 2.7;
    cout << "Minimum Speed 2: " << sol.minSpeedOnTime(dist, hour2) << endl; 
    // Output: 3
    
    return 0;
}




















/*
 * Problem: 1870. Minimum Speed to Arrive on Time (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে কিছু ট্রেনের দূরত্বের অ্যারে `dist` এবং একটি নির্দিষ্ট সময় `hour` দেওয়া আছে।
 * আপনাকে একটি ধ্রুবক (constant) স্পিড `speed` বের করতে হবে যেন আপনি `hour` সময়ের মধ্যে গন্তব্যে পৌঁছাতে পারেন।
 * ট্রেনের শর্ত হলো: প্রতিটি ট্রেন পূর্ণ ঘন্টায় (integer hour) ছাড়ে। অর্থাৎ যদি একটি ট্রেনে ১.২ ঘন্টা লাগে, তবে আপনাকে পরবর্তী ট্রেনের জন্য ২ ঘন্টা পর্যন্ত অপেক্ষা করতে হবে (ceil value)।
 * তবে শেষ ট্রেনের ক্ষেত্রে এই নিয়ম নেই, সেটি ফ্র্যাকশন সময় নিতে পারে।
 * 
 * Optimal Approach (Binary Search on Answer):
 * ১. স্পিডের রেঞ্জ: `left = 1`, `right = 10^7` (প্রশ্নে দেওয়া সর্বোচ্চ লিমিট)।
 * ২. `mid` (speed) নেব এবং মোট সময় ক্যালকুলেট করব।
 * ৩. সময় ক্যালকুলেশন: 
 *    প্রথম থেকে (N-2) তম ট্রেন পর্যন্ত: `ceil((double)dist[i] / speed)`
 *    শেষ ট্রেন: `(double)dist.back() / speed`
 * ৪. যদি `total_time <= hour` হয়, তবে স্পিড কমানোর চেষ্টা করব (`right = mid`)।
 * ৫. অন্যথায়, স্পিড বাড়াব (`left = mid + 1`)।
 * ৬. যদি কোনো স্পিডেই পৌঁছানো সম্ভব না হয় (যেমন `dist` এর সাইজ `hour` এর চেয়ে বড়), তবে -1 রিটার্ন।
 * 
 * Time Complexity: O(N log(10^7))
 * Space Complexity: O(1)
 */
// যদি ট্রেনের সংখ্যা সময়ের চেয়ে বেশি হয় (যেমন ট্রেন ৩টি, কিন্তু সময় ২ ঘন্টা), 
// তবে যত স্পিডেই যাই না কেন, প্রথম ২টা ট্রেনেই ২ ঘন্টা চলে যাবে।