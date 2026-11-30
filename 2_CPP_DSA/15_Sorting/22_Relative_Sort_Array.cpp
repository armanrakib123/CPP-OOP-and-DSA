#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<int> relativeSortArray(vector<int>& arr1, vector<int>& arr2) {
        map<int, int> count;
        
        // ১. ফ্রিকোয়েন্সি গোনা (std::map অটোমেটিক্যালি key অনুযায়ী সর্ট করে)
        for (int num : arr1) {
            count[num]++;
        }
        
        vector<int> result;
        
        // ২. arr2 এর সিরিয়াল অনুযায়ী result এ যোগ করা
        for (int num : arr2) {
            while (count[num] > 0) {
                result.push_back(num);
                count[num]--;
            }
            count.erase(num); // কাজ শেষ, ম্যাপ থেকে মুছে দাও
        }
        
        // ৩. বাকি উপাদানগুলো যোগ করা (এগুলো আগে থেকেই সর্টেড)
        for (auto& entry : count) {
            while (entry.second > 0) {
                result.push_back(entry.first);
                entry.second--;
            }
        }
        
        return result;
    }
};

int main() {
    vector<int> arr1 = {2, 3, 1, 3, 2, 4, 6, 7, 9, 2, 19};
    vector<int> arr2 = {2, 1, 4, 3, 9, 6};
    
    Solution sol;
    vector<int> res = sol.relativeSortArray(arr1, arr2);
    
    cout << "Relative Sorted Array: ";
    for (int num : res) cout << num << " ";
    cout << endl;
    // Output: 2 2 2 1 4 3 3 9 6 7 19
    
    return 0;
}





























/*
 * Problem: 1122. Relative Sort Array (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি অ্যারে `arr1` এবং `arr2` দেওয়া আছে। `arr2` এর উপাদানগুলো ইউনিক এবং তারা সবাই `arr1` এ আছে।
 * `arr1` কে এমনভাবে সর্ট করতে হবে যেন এর উপাদানগুলোর সিরিয়াল (relative order) ঠিক `arr2` এর মতো হয়।
 * যে উপাদানগুলো `arr2` তে নেই, তাদেরকে `arr1` এর শেষে ছোট থেকে বড় (ascending) অর্ডারে রাখতে হবে।
 * 
 * Optimal Approach (Counting Sort with Map):
 * ১. `arr1` এর প্রতিটি উপাদানের ফ্রিকোয়েন্সি বের করার জন্য একটি `std::map` (যা অটোমেটিক্যালি সর্ট করে রাখে) ব্যবহার করব।
 * ২. এরপর `arr2` এর উপর দিয়ে লুপ চালাব। `arr2` এর প্রতিটি উপাদানের ফ্রিকোয়েন্সি অনুযায়ী 
 *    ততবার উপাদানটিকে `result` অ্যারেতে রাখব এবং ম্যাপ থেকে সেটি মুছে দেব (বা ফ্রিকোয়েন্সি 0 করে দেব)।
 * ৩. `arr2` শেষ হওয়ার পর, ম্যাপে যে উপাদানগুলো বাকি থাকবে, সেগুলো `arr2` তে ছিল না।
 * ৪. যেহেতু আমরা `std::map` ব্যবহার করেছি, তাই এই বাকি উপাদানগুলো আগে থেকেই সর্টেড অবস্থায় আছে। 
 *    আমরা শুধু এদেরকে `result` এর শেষে যোগ করে দেব।
 * 
 * Time Complexity: O(N log N) - ম্যাপে ইনসার্ট করার জন্য।
 * Space Complexity: O(N) - ম্যাপ এবং রেজাল্ট অ্যারের জন্য।
 */