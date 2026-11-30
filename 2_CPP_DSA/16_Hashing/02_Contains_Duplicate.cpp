#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;


class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;
        
        for (int num : nums) {
            // যদি সংখ্যাটি আগে থেকেই সেটে থাকে
            if (seen.find(num) != seen.end()) {
                return true;
            }
            // না থাকলে সেটে ঢোকাও
            seen.insert(num);
        }
        
        return false;
    }
};

int main() {
    vector<int> nums1 = {1, 2, 3, 1};
    vector<int> nums2 = {1, 2, 3, 4};
    
    Solution sol;
    cout << "Contains Duplicate (1): " << (sol.containsDuplicate(nums1) ? "True" : "False") << endl; // Output: True
    cout << "Contains Duplicate (2): " << (sol.containsDuplicate(nums2) ? "True" : "False") << endl; // Output: False
    
    return 0;
}



















/*
 * Problem: 217. Contains Duplicate (LeetCode Easy) - **FAANG Hash Set Basics**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে। 
 * যদি কোনো উপাদান অন্তত দুইবার থাকে, তবে `true` রিটার্ন করো। 
 * আর যদি সবগুলো উপাদান ইউনিক হয়, তবে `false` রিটার্ন করো।
 * 
 * Optimal Approach (Hash Set):
 * ১. একটি আনঅর্ডারড সেট (Hash Set) `seen` নেব। সেট শুধু ইউনিক ভ্যালু রাখতে পারে।
 * ২. অ্যারের প্রতিটি উপাদানের জন্য লুপ চালাব।
 * ৩. যদি উপাদানটি আগে থেকেই সেটে থাকে (`seen.count(num) > 0`), 
 *    তার মানে এটি একটি ডুপ্লিকেট! সাথে সাথে `true` রিটার্ন করব।
 * ৪. যদি না থাকে, তবে উপাদানটি সেটে ইনসার্ট (insert) করব।
 * ৫. পুরো লুপ শেষ হওয়ার পরও যদি ডুপ্লিকেট না পাওয়া যায়, তার মানে সব ইউনিক, তাই `false` রিটার্ন করব।
 * 
 * Time Complexity: O(N) (লুপ একবার চলে এবং সেটে সার্চ করতে O(1) সময় লাগে)।
 * Space Complexity: O(N) (সবগুলো উপাদান ইউনিক হলে সেটে N টি উপাদান রাখতে হবে)।
 */