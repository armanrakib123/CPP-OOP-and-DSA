#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>

using namespace std;


class Solution {
private:
    void addWordsToMap(string s, unordered_map<string, int>& countMap) {
        stringstream ss(s);
        string word;
        while (ss >> word) {
            countMap[word]++;
        }
    }

public:
    vector<string> uncommonFromSentences(string s1, string s2) {
        unordered_map<string, int> countMap;
        
        addWordsToMap(s1, countMap);
        addWordsToMap(s2, countMap);
        
        vector<string> result;
        for (auto& entry : countMap) {
            if (entry.second == 1) {
                result.push_back(entry.first);
            }
        }
        
        return result;
    }
};

int main() {
    string s1 = "this apple is sweet";
    string s2 = "this apple is sour";
    
    Solution sol;
    vector<string> res = sol.uncommonFromSentences(s1, s2);
    
    cout << "Uncommon Words: ";
    for (string w : res) cout << w << " ";
    cout << endl;
    // Output: sweet sour
    
    return 0;
}























/*
 * Problem: 884. Uncommon Words from Two Sentences (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি বাক্য (sentences) `s1` এবং `s2` দেওয়া আছে। 
 * একটি শব্দকে "Uncommon" (অস্বাভাবিক) বলা হবে যদি:
 * ১. এটি যেকোনো একটি বাক্যে ঠিক একবার (exactly once) আসে।
 * ২. এবং অন্য বাক্যে একেবারেই না আসে (does not appear at all)।
 * 
 * Optimal Approach (Single Hash Map):
 * এই প্রবলেমটিকে খুব সহজে সমাধান করা যায় যদি আমরা দুটি বাক্যকে জোড়া (concatenate) লাগিয়ে 
 * একটি বড় বাক্য বানাই এবং তারপর সবগুলোর ফ্রিকোয়েন্সি গুনি।
 * কারণ: 
 * - যদি কোনো শব্দ Uncommon হয়, তবে তার মোট ফ্রিকোয়েন্সি হবে ঠিক 1 (কারণ এটি এক বাক্যে একবার আছে এবং অন্যটিতে নেই)।
 * - যদি কোনো শব্দ কমন হয় বা এক বাক্যে একাধিকবার থাকে, তবে তার ফ্রিকোয়েন্সি > 1 হবে।
 * 
 * ১. একটি Hash Map `countMap` নেব।
 * ২. `s1` এবং `s2` থেকে `stringstream` ব্যবহার করে শব্দগুলো আলাদা করে তাদের কাউন্ট বাড়াব।
 * ৩. এরপর ম্যাপের উপর লুপ চালিয়ে দেখব কোন শব্দগুলোর ফ্রিকোয়েন্সি ঠিক 1। 
 * ৪. সেগুলো রেজাল্ট অ্যারেতে পুশ করে রিটার্ন করব।
 * 
 * Time Complexity: O(N + M) - যেখানে N এবং M হলো s1 এবং s2 এর দৈর্ঘ্য।
 * Space Complexity: O(N + M) - ম্যাপ এবং রেজাল্টের জন্য।
 */