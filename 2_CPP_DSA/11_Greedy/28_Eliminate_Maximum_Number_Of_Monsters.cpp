#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;


class Solution {
public:
    int eliminateMaximum(vector<int>& dist, vector<int>& speed) {
        int n = dist.size();
        vector<int> time(n);
        
        // ১. পৌঁছানোর সময় ক্যালকুলেট করা
        for (int i = 0; i < n; i++) {
            // Ceil ডিভিশন (a / b) = (a + b - 1) / b
            time[i] = (dist[i] + speed[i] - 1) / speed[i];
        }
        
        // ২. সর্টিং
        sort(time.begin(), time.end());
        
        int current_time = 0;
        
        // ৩. মনস্টার মারা
        for (int i = 0; i < n; i++) {
            // যদি মনস্টার আগেই পৌঁছে গিয়ে থাকে
            if (time[i] <= current_time) {
                return i; // এখন পর্যন্ত i টি মারা হয়েছে
            }
            current_time++; // একটি মারা হলো, সময় বাড়লো
        }
        
        return n; // সবগুলো মারা সম্ভব হয়েছে
    }
};

int main() {
    vector<int> dist = {1, 3, 4};
    vector<int> speed = {1, 1, 1};
    
    Solution sol;
    cout << "Max monsters eliminated: " << sol.eliminateMaximum(dist, speed) << endl; 
    // Output: 3
    
    return 0;
}



















/*
 * Problem: 1921. Eliminate Maximum Number of Monsters (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু মনস্টার (monsters) শহরের দিকে আসছে। তাদের দূরত্ব `dist` এবং স্পিড `speed` দেওয়া আছে।
 * আপনি প্রতি মিনিটে একটি মনস্টার মারতে পারেন (t=0 থেকে শুরু)।
 * যদি কোনো মনস্টার শহরে পৌঁছে যায় (দূরত্ব <= 0), তবে খেলা শেষ। 
 * সর্বোচ্চ কয়টি মনস্টার মারতে পারবেন?
 * 
 * Optimal Approach (Greedy):
 * ১. প্রতিটি মনস্টার শহরে পৌঁছাতে কত সময় (time) নেবে তা বের করতে হবে।
 *    `time[i] = ceil(dist[i] / speed[i])` (ফ্লোটিং পয়েন্টের জন্য ceil)। 
 *    বা `time[i] = (dist[i] + speed[i] - 1) / speed[i]`।
 * ২. এরপর `time` অ্যারেটিকে ছোট থেকে বড় সর্ট করব। 
 *    কারণ যে মনস্টার আগে পৌঁছাবে, তাকে আগে মারতে হবে (Greedy choice)।
 * ৩. এরপর একটি `currentTime = 0` নিয়ে লুপ চালাব।
 * ৪. যদি `time[i] <= currentTime` হয়, তার মানে মনস্টারটি আমরা গুলি করার আগেই শহরে পৌঁছে গেছে! 
 *    সুতরাং খেলা এখানেই শেষ, ব্রেক করব।
 * ৫. অন্যথায় আমরা মনস্টারটিকে মেরে ফেলব এবং `currentTime++` করব।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(N) - time অ্যারের জন্য।
 */