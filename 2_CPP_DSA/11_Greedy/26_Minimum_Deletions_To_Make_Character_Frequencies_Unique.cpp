#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>

using namespace std;

class Solution {
public:
    int minDeletions(string s) {
        vector<int> freq(26, 0);
        
        // ১. ফ্রিকোয়েন্সি কাউন্ট
        for (char c : s) {
            freq[c - 'a']++;
        }
        
        unordered_set<int> seen;
        int deletions = 0;
        
        // ২. প্রতিটি ফ্রিকোয়েন্সি চেক করা
        for (int i = 0; i < 26; i++) {
            int current_freq = freq[i];
            
            // যদি এটি 0 না হয় এবং সেটে আগে থেকেই থাকে
            while (current_freq > 0 && seen.find(current_freq) != seen.end()) {
                current_freq--;
                deletions++;
            }
            
            // নতুন ইউনিক ফ্রিকোয়েন্সি সেটে যোগ করা (যদি 0 না হয়)
            if (current_freq > 0) {
                seen.insert(current_freq);
            }
        }
        
        return deletions;
    }
};

int main() {
    string s = "aaabbbcc";
    
    Solution sol;
    cout << "Min Deletions: " << sol.minDeletions(s) << endl; 
    // Output: 2 (Delete one 'b' and one 'c' to get freqs: a=3, b=2, c=1)
    
    return 0;
}






















/*
 * Problem: 1647. Minimum Deletions to Make Character Frequencies Unique (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিং দেওয়া আছে। আমরা কিছু অক্ষর ডিলিট (delete) করতে পারি। 
 * ডিলিট করার পর স্ট্রিংটিতে থাকা প্রতিটি অক্ষরের ফ্রিকোয়েন্সি (count) একে অপরের থেকে আলাদা (unique) হতে হবে।
 * সর্বনিম্ন কতগুলো অক্ষর ডিলিট করতে হবে?
 * 
 * Optimal Approach (Greedy with HashSet):
 * ১. প্রথমে প্রতিটি অক্ষরের ফ্রিকোয়েন্সি বের করব।
 * ২. একটি `unordered_set` (seen_frequencies) ব্যবহার করব যা ট্র্যাক করবে কোন ফ্রিকোয়েন্সিগুলো আগে নেওয়া হয়েছে।
 * ৩. প্রতিটি ফ্রিকোয়েন্সি ধরে চেক করব:
 *    - যদি এই ফ্রিকোয়েন্সিটি আগে থেকেই সেটে থাকে, তবে আমরা এটিকে 1 কমাব (`freq--`) এবং `deletions++` করব।
 *    - যতক্ষণ এটি সেটে থাকবে এবং `freq > 0` থাকবে, ততক্ষণ এটি কমাতে থাকব (Greedy)।
 *    - ইউনিক একটি ফ্রিকোয়েন্সি পেলে তাকে সেটে ইনসার্ট করব।
 * 
 * Time Complexity: O(N + K^2) - যেখানে N হলো স্ট্রিংয়ের দৈর্ঘ্য এবং K হলো ইউনিক অক্ষরের সংখ্যা (সর্বোচ্চ 26)। তাই এটি মূলত O(N)।
 * Space Complexity: O(K) = O(1)
 */