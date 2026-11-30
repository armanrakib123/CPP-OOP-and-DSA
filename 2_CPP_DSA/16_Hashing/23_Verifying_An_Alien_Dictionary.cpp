#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;


class Solution {
public:
    bool isAlienSorted(vector<string>& words, string order) {
        vector<int> alien_rank(26);
        
        // ১. অক্ষরের র‍্যাঙ্ক সেট করা
        for (int i = 0; i < order.length(); i++) {
            alien_rank[order[i] - 'a'] = i;
        }
        
        // ২. পাশাপাশি শব্দ তুলনা করা
        for (int i = 0; i < words.size() - 1; i++) {
            string w1 = words[i];
            string w2 = words[i + 1];
            
            bool foundDifference = false;
            
            // ছোট স্ট্রিংটির দৈর্ঘ্য পর্যন্ত লুপ চলবে
            for (int j = 0; j < min(w1.length(), w2.length()); j++) {
                if (w1[j] != w2[j]) {
                    // যদি প্রথম শব্দের অক্ষরটি দ্বিতীয়টির চেয়ে বড় হয় (এলিয়েন র‍্যাঙ্ক অনুযায়ী)
                    if (alien_rank[w1[j] - 'a'] > alien_rank[w2[j] - 'a']) {
                        return false;
                    }
                    foundDifference = true;
                    break; // প্রথম অমিল পেয়ে গেছি এবং ঠিক আছে, তাই ব্রেক
                }
            }
            
            // যদি কোনো অমিল না থাকে এবং প্রথম শব্দ বড় হয় (যেমন w1="apple", w2="app")
            if (!foundDifference && w1.length() > w2.length()) {
                return false;
            }
        }
        
        return true;
    }
};

int main() {
    vector<string> words = {"hello", "leetcode"};
    string order = "hlabcdefgijkmnopqrstuvwxyz";
    
    Solution sol;
    cout << "Is Alien Sorted? " << (sol.isAlienSorted(words, order) ? "Yes" : "No") << endl; 
    // Output: Yes
    
    return 0;
}




























/*
 * Problem: 953. Verifying an Alien Dictionary (LeetCode Easy) - **FAANG String Custom Order**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এলিয়েনদের একটি ভাষা আছে যেখানে ইংরেজি অক্ষরগুলোই ব্যবহার করা হয়, কিন্তু তাদের সিরিয়াল (order) ভিন্ন।
 * যেমন: "hlabcdefg..."। 
 * কিছু শব্দের একটি লিস্ট (words) এবং ওই এলিয়েন `order` দেওয়া আছে।
 * আপনাকে চেক করতে হবে শব্দগুলো কি এলিয়েন ডিকশনারি অনুযায়ী সঠিকভাবে সর্টেড (sorted) আছে কিনা।
 * 
 * Optimal Approach (Hash Map / Array for Rank):
 * ১. প্রথমে `order` এর অক্ষরগুলোর জন্য একটি `rank` বা সিরিয়াল ম্যাপ তৈরি করব। 
 *    (যেমন: h=0, l=1, a=2...)
 *    যেহেতু 26 টি অক্ষর, আমরা 26 সাইজের একটি অ্যারে `alien_rank` ব্যবহার করতে পারি।
 * ২. এরপর `words` এর প্রতিটি পাশাপাশি দুটি শব্দ (word1 এবং word2) তুলনা করব।
 * ৩. দুটি শব্দের অক্ষরগুলো এক এক করে (i দিয়ে) মেলাব:
 *    - যদি `word1[i]` এবং `word2[i]` আলাদা হয়, তবে দেখব কার র‍্যাঙ্ক ছোট।
 *      - যদি `word1` এর র‍্যাঙ্ক বড় হয়, তবে এটি সর্টেড নেই! (Return false)।
 *      - যদি `word1` এর র‍্যাঙ্ক ছোট হয়, তবে এটি ঠিক আছে। আমরা লুপ ব্রেক করে পরের শব্দে যাব।
 *    - যদি সবগুলো অক্ষর মিলে যায়, কিন্তু `word1` এর দৈর্ঘ্য `word2` এর চেয়ে বড় হয় 
 *      (যেমন "apple" এবং "app"), তবে এটি ডিকশনারি রুল ভঙ্গ করে (Return false)।
 * 
 * Time Complexity: O(C) - যেখানে C হলো সবগুলো শব্দের মোট অক্ষরের সংখ্যা।
 * Space Complexity: O(1) - 26 সাইজের ফিক্সড অ্যারে।
 */