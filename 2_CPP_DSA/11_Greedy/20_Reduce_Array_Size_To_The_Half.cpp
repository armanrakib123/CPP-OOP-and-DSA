#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;


class Solution {
public:
    int minSetSize(vector<int>& arr) {
        unordered_map<int, int> count;
        for (int num : arr) {
            count[num]++;
        }
        
        // ফ্রিকোয়েন্সিগুলো নিয়ে একটি আলাদা অ্যারে বানানো
        vector<int> freqs;
        for (auto& pair : count) {
            freqs.push_back(pair.second);
        }
        
        // বড় থেকে ছোট সর্ট
        sort(freqs.rbegin(), freqs.rend());
        
        int removed_elements = 0;
        int target_removal = arr.size() / 2;
        int set_size = 0;
        
        for (int f : freqs) {
            removed_elements += f;
            set_size++;
            if (removed_elements >= target_removal) {
                break;
            }
        }
        
        return set_size;
    }
};

int main() {
    vector<int> arr = {3, 3, 3, 3, 5, 5, 5, 2, 2, 7};
    
    Solution sol;
    cout << "Min set size to reduce to half: " << sol.minSetSize(arr) << endl; 
    // Output: 2 (3 এবং 5 কে মুছে ফেললে 7টি উপাদান মুছে যাবে, যা 10 এর অর্ধেকের বেশি)
    
    return 0;
}





















/*
 * Problem: 1338. Reduce Array Size to The Half (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ইন্টিজার অ্যারে দেওয়া আছে। 
 * আমরা যেকোনো সংখ্যার সেট (set) বেছে নিয়ে অ্যারে থেকে সেই সংখ্যাগুলোর সব উপস্থিতি মুছে ফেলতে পারি।
 * অ্যারের সাইজ অন্তত অর্ধেক (half) করতে হলে সর্বনিম্ন কয়টি ভিন্ন ভিন্ন সংখ্যা বেছে নিতে হবে?
 * 
 * Optimal Approach (Greedy with Hashing):
 * ১. প্রথমে প্রতিটি সংখ্যার ফ্রিকোয়েন্সি (count) বের করব। 
 * ২. যেহেতু আমরা সর্বনিম্ন সংখ্যক ভিন্ন ভিন্ন সংখ্যা বেছে নিতে চাই, 
 *    তাই যাদের ফ্রিকোয়েন্সি সবচেয়ে বেশি (যারা সবচেয়ে বেশিবার আছে) তাদেরকে আগে মুছে ফেলব (Greedy)।
 * ৩. ফ্রিকোয়েন্সিগুলোকে বড় থেকে ছোট সর্ট করব।
 * ৪. এরপর ফ্রিকোয়েন্সিগুলো যোগ করতে থাকব যতক্ষণ না তাদের যোগফল অ্যারের সাইজের অর্ধেকের সমান বা বেশি হয়। 
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(N) - হ্যাশম্যাপ এবং ফ্রিকোয়েন্সি অ্যারের জন্য।
 */