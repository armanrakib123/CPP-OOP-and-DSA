#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <algorithm>

using namespace std;


class Solution {
private:
    struct Compare {
        bool operator()(const pair<int, string>& a, const pair<int, string>& b) {
            // যদি ফ্রিকোয়েন্সি সমান হয়, তবে অ্যালফাবেটিক্যালি বড়টি (Lexicographically greater) টপে থাকবে
            if (a.first == b.first) {
                return a.second < b.second;
            }
            // অন্যথায়, ছোট ফ্রিকোয়েন্সি টপে থাকবে (Min-Heap)
            return a.first > b.first;
        }
    };

public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        unordered_map<string, int> countMap;
        for (string word : words) {
            countMap[word]++;
        }
        
        // Priority Queue (Min-Heap) with custom compare
        priority_queue<pair<int, string>, vector<pair<int, string>>, Compare> minHeap;
        
        for (auto& entry : countMap) {
            minHeap.push({entry.second, entry.first});
            
            if (minHeap.size() > k) {
                minHeap.pop(); // সবচেয়ে কম প্রায়োরিটির শব্দ বাদ দাও
            }
        }
        
        vector<string> result;
        while (!minHeap.empty()) {
            result.push_back(minHeap.top().second);
            minHeap.pop();
        }
        
        // Min-Heap থেকে ছোট থেকে বড় হিসেবে বেরিয়েছে, তাই রিভার্স করতে হবে
        reverse(result.begin(), result.end());
        return result;
    }
};

int main() {
    vector<string> words = {"i", "love", "leetcode", "i", "love", "coding"};
    int k = 2;
    
    Solution sol;
    vector<string> res = sol.topKFrequent(words, k);
    
    cout << "Top " << k << " Frequent Words:\n";
    for (string w : res) {
        cout << w << endl;
    }
    // Output: 
    // i
    // love (কারণ i অ্যালফাবেটিক্যালি love এর আগে আসে)
    
    return 0;
}

























/*
 * Problem: 692. Top K Frequent Words (LeetCode Medium) - **FAANG Priority Queue with Custom Compare**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু স্ট্রিং (words) দেওয়া আছে। সবচেয়ে বেশি ফ্রিকোয়েন্সির `k` টি শব্দ রিটার্ন করতে হবে।
 * শর্ত: 
 * ১. ফ্রিকোয়েন্সি বেশি হলে আগে আসবে।
 * ২. ফ্রিকোয়েন্সি সমান হলে "Lexicographical order" (অ্যালফাবেটিক্যালি) সর্ট করতে হবে (যে ছোট সে আগে আসবে)।
 * 
 * Optimal Approach (Hash Map + Min-Heap with Custom Comparator):
 * ১. একটি ম্যাপে প্রতিটি শব্দের ফ্রিকোয়েন্সি গুনব।
 * ২. একটি Min-Heap ব্যবহার করব যাতে আমরা সবসময় সবচেয়ে কম প্রায়োরিটির (কম ফ্রিকোয়েন্সি) শব্দটি পপ করতে পারি।
 * ৩. কাস্টম কম্পারেটর লজিক (Min-Heap এর জন্য):
 *    - যদি ফ্রিকোয়েন্সি আলাদা হয়: `freq a > freq b` (ছোট ফ্রিকোয়েন্সি টপে থাকবে)।
 *    - যদি ফ্রিকোয়েন্সি সমান হয়: `word a < word b` (অ্যালফাবেটিক্যালি বড় শব্দটি টপে থাকবে, কারণ আমরা اسے পপ করে বাদ দিতে চাই!)।
 * ৪. হিপের সাইজ `k` এর বেশি হলে পপ করব।
 * ৫. শেষে হিপ থেকে শব্দগুলো বের করে রিভার্স (reverse) করে রিটার্ন করব (কারণ Min-Heap সবচেয়ে কম প্রায়োরিটির শব্দ আগে বের করবে)।
 * 
 * Time Complexity: O(N log K * L) - L হলো শব্দের দৈর্ঘ্য (string comparison এর জন্য)।
 * Space Complexity: O(N * L) - ম্যাপ এবং হিপের জন্য।
 */