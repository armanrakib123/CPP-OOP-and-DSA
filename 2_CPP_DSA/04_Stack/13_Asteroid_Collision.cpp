#include <iostream>
#include <vector>
#include <stack>
#include <cmath>

using namespace std;

class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        vector<int> st; // C++ এ vector কেই Stack হিসেবে ব্যবহার করা সহজ, কারণ শেষে রিটার্ন করতে সুবিধা হয়
        
        for (int ast : asteroids) {
            bool destroyed = false;
            
            // সংঘর্ষের শর্ত: স্ট্যাক খালি নয়, বর্তমান গ্রহাণু নেগেটিভ এবং স্ট্যাকের টপ পজিটিভ
            while (!st.empty() && ast < 0 && st.back() > 0) {
                if (st.back() < abs(ast)) {
                    // স্ট্যাকের টপ ছোট, তাই সেটি ধ্বংস হলো। লুপ চলবে।
                    st.pop_back();
                } else if (st.back() == abs(ast)) {
                    // দুটি সমান, তাই দুটিই ধ্বংস। লুপ বন্ধ।
                    st.pop_back();
                    destroyed = true;
                    break;
                } else {
                    // স্ট্যাকের টপ বড়, তাই বর্তমান গ্রহাণু ধ্বংস। লুপ বন্ধ।
                    destroyed = true;
                    break;
                }
            }
            
            // যদি বর্তমান গ্রহাণুটি ধ্বংস না হয়ে থাকে, তবে স্ট্যাকে রাখব
            if (!destroyed) {
                st.push_back(ast);
            }
        }
        
        return st;
    }
};

// টেস্টিং ফাংশন
int main() {
    Solution sol;
    vector<int> asteroids = {5, 10, -5};
    vector<int> result = sol.asteroidCollision(asteroids);
    
    cout << "Remaining Asteroids: [ ";
    for (int res : result) cout << res << " ";
    cout << "]" << endl; // Output: [ 5 10 ]
    
    return 0;
}






















/*
 * Problem: 735. Asteroid Collision (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * গ্রহাণুর (Asteroid) একটি অ্যারে দেওয়া আছে। 
 * ধনাত্মক (Positive) মানে গ্রহাণুটি ডানদিকে যাচ্ছে এবং ঋণাত্মক (Negative) মানে বামদিকে যাচ্ছে।
 * যখন একটি ডানদিকে যাওয়া গ্রহাণুর সাথে একটি বামদিকে যাওয়া গ্রহাণুর সংঘর্ষ (Collision) হয়, তখন যেটি ছোট সেটি ধ্বংস হয়ে যায়। 
 * দুটি সমান হলে দুটিই ধ্বংস হয়। একই দিকে যাওয়া গ্রহাণু কখনো সংঘর্ষ করে না।
 * আমাদের বের করতে হবে সব সংঘর্ষের পর কোন গ্রহাণুগুলো বেঁচে থাকবে।
 * 
 * Optimal Approach (Using Stack):
 * আমরা অ্যারে ট্রাভার্স করব:
 * ১. যদি গ্রহাণুটি পজিটিভ হয় (ডানদিকে যায়), তবে সোজা স্ট্যাকে পুশ করব।
 * ২. যদি গ্রহাণুটি নেগেটিভ হয় (বামদিকে যায়), তবে সংঘর্ষ হওয়ার সম্ভাবনা আছে (যদি স্ট্যাকের টপে পজিটিভ থাকে)।
 * ৩. সংঘর্ষ হলে:
 *    - যদি স্ট্যাকের টপের সাইজ নেগেটিভ গ্রহাণুর চেয়ে ছোট হয়, তবে টপ ধ্বংস হবে (pop) এবং আমরা আবার চেক করব।
 *    - যদি সমান হয়, তবে দুটিই ধ্বংস হবে (pop এবং break)।
 *    - যদি টপ বড় হয়, তবে নেগেটিভ গ্রহাণুটি ধ্বংস হবে (break)।
 * ৪. যদি স্ট্যাক খালি হয় বা টপেও নেগেটিভ গ্রহাণু থাকে, তবে কোনো সংঘর্ষ হবে না, তাই নেগেটিভটিকে পুশ করব।
 * 
 * Time Complexity: O(n) - প্রতিটি গ্রহাণু সর্বোচ্চ একবার পুশ এবং একবার পপ হয়।
 * Space Complexity: O(n) - স্ট্যাকের জন্য।
 */