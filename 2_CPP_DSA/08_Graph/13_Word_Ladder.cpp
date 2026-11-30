#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <queue>

using namespace std;


class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        
        // যদি endWord ডিকশনারিতে না থাকে, পৌঁছানো সম্ভব নয়
        if (wordSet.find(endWord) == wordSet.end()) return 0;
        
        queue<pair<string, int>> q;
        q.push({beginWord, 1});
        
        while (!q.empty()) {
            string word = q.front().first;
            int steps = q.front().second;
            q.pop();
            
            // যদি endWord পেয়ে যাই
            if (word == endWord) return steps;
            
            // প্রতিটি অক্ষর পরিবর্তন করে দেখা
            for (int i = 0; i < word.length(); i++) {
                char originalChar = word[i];
                
                for (char ch = 'a'; ch <= 'z'; ch++) {
                    word[i] = ch;
                    
                    // যদি নতুন শব্দটি ডিকশনারিতে থাকে
                    if (wordSet.find(word) != wordSet.end()) {
                        q.push({word, steps + 1});
                        wordSet.erase(word); // ভিজিটেড মার্ক করা
                    }
                }
                
                word[i] = originalChar; // আবার আগের অবস্থায় ফিরিয়ে আনা
            }
        }
        
        return 0; // পৌঁছানো সম্ভব না হলে
    }
};

int main() {
    string beginWord = "hit";
    string endWord = "cog";
    vector<string> wordList = {"hot", "dot", "dog", "lot", "log", "cog"};
    
    Solution sol;
    cout << "Shortest Path Length: " << sol.ladderLength(beginWord, endWord, wordList) << endl; 
    // Output: 5 (hit -> hot -> dot -> dog -> cog)
    
    return 0;
}



























/*
 * Problem: 127. Word Ladder (LeetCode Hard) - **FAANG Very Important BFS**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের একটি `beginWord`, একটি `endWord` এবং একটি ডিকশনারি `wordList` দেওয়া আছে।
 * আমাদের beginWord থেকে endWord এ পৌঁছাতে হবে, তবে নিয়ম হলো:
 * ১. প্রতিবার মাত্র ১টি অক্ষর পরিবর্তন করা যাবে।
 * ২. পরিবর্তিত নতুন শব্দটি অবশ্যই `wordList` এ থাকতে হবে।
 * আমাদের বের করতে হবে শর্টেস্ট ট্রান্সফরমেশন সিকোয়েন্সের দৈর্ঘ্য (Shortest Path)।
 * 
 * Optimal Approach (BFS):
 * যেহেতু শর্টেস্ট পাথ বের করতে হবে, তাই BFS সবচেয়ে ভালো উপায়।
 * ১. প্রথমে `wordList` কে একটি Hash Set এ রাখব (যাতে O(1) সময়ে সার্চ করা যায়)।
 * ২. একটি Queue তে `{বর্তমান শব্দ, স্টেপ সংখ্যা}` রাখব। 
 * ৩. Queue থেকে শব্দ বের করে তার প্রতিটি অক্ষরের (position) জন্য 'a' থেকে 'z' পর্যন্ত সবগুলো অক্ষর বসিয়ে দেখব নতুন কোনো ভ্যালিড শব্দ তৈরি হয় কিনা।
 * ৪. যদি নতুন শব্দটি সেটে থাকে, তবে তাকে Queue তে পুশ করব এবং সেট থেকে রিমুভ করে দেব (visited)।
 * ৫. যখনই নতুন শব্দটি `endWord` এর সমান হবে, তখন `স্টেপ + 1` রিটার্ন করব।
 * 
 * Time Complexity: O(N * L^2) - N হলো ডিকশনারির শব্দ সংখ্যা, L হলো প্রতিটি শব্দের দৈর্ঘ্য। (প্রতিটি শব্দে L টি ক্যারেক্টার পরিবর্তন এবং সাবস্ট্রিং তৈরিতে O(L) সময় লাগে)।
 * Space Complexity: O(N * L) - Queue এবং Hash Set এর জন্য।
 */