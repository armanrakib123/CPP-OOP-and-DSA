#include <iostream>
#include <vector>
#include <map>

using namespace std;


class Solution {
public:
    bool isNStraightHand(vector<int>& hand, int groupSize) {
        if (hand.size() % groupSize != 0) return false;
        
        map<int, int> count;
        for (int card : hand) {
            count[card]++;
        }
        
        // ম্যাপ অটোমেটিক্যালি Key অনুযায়ী সর্ট করে রাখে
        for (auto it = count.begin(); it != count.end(); ++it) {
            int startCard = it->first;
            int freq = it->second;
            
            if (freq > 0) {
                // এই কার্ড দিয়ে যতগুলো গ্রুপ শুরু হতে পারে, সবগুলো একসাথে বানাব
                for (int i = 0; i < groupSize; i++) {
                    if (count[startCard + i] < freq) {
                        return false; // প্রয়োজনীয় কার্ড নেই
                    }
                    count[startCard + i] -= freq; // কার্ডগুলো ব্যবহার করা হলো
                }
            }
        }
        
        return true;
    }
};

int main() {
    vector<int> hand = {1, 2, 3, 6, 2, 3, 4, 7, 8};
    int groupSize = 3;
    
    Solution sol;
    cout << "Can divide into straight hands? " << (sol.isNStraightHand(hand, groupSize) ? "Yes" : "No") << endl; 
    // Output: Yes (1,2,3), (2,3,4), (6,7,8)
    
    return 0;
}























/*
 * Problem: 846. Hand of Straights (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু তাসের একটি হাত (hand) দেওয়া আছে। তাসগুলোকে `groupSize` সাইজের গ্রুপে ভাগ করতে হবে, 
 * যেন প্রতিটি গ্রুপের তাসগুলো পর পর সংখ্যা (consecutive numbers) হয় (যেমন: 1, 2, 3)।
 * 
 * Optimal Approach (Greedy with Map):
 * ১. প্রথমে আমরা চেক করব মোট তাসের সংখ্যা `groupSize` দিয়ে ভাগ করা যায় কিনা। না গেলে False।
 * ২. আমরা একটি `map` বা `TreeMap` ব্যবহার করব, যা তাসগুলোকে সর্ট করে রাখবে এবং ফ্রিকোয়েন্সি ট্র্যাক করবে।
 * ৩. ম্যাপের সবচেয়ে ছোট কার্ডটি (start) নেব। এটি অবশ্যই কোনো একটি গ্রুপের প্রথম কার্ড হতে হবে।
 * ৪. এরপর `start` থেকে শুরু করে `start + groupSize - 1` পর্যন্ত সবগুলো কার্ড ম্যাপ থেকে ১টি করে কমিয়ে দেব।
 * ৫. যদি কোনো একটি কার্ড ম্যাপে না পাওয়া যায় (ফ্রিকোয়েন্সি 0 হয়ে যায়), তবে গ্রুপ বানানো অসম্ভব, রিটার্ন False।
 * ৬. সব কার্ড শেষ হয়ে গেলে রিটার্ন True।
 * 
 * Time Complexity: O(N log N) - ম্যাপে ইনসার্ট এবং লুপ চালানোর জন্য।
 * Space Complexity: O(N) - ম্যাপের জন্য।
 */