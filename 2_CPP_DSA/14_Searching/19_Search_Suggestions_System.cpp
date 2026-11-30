#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;


class Solution {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        sort(products.begin(), products.end());
        
        vector<vector<string>> result;
        int left = 0;
        int right = products.size() - 1;
        
        for (int i = 0; i < searchWord.length(); i++) {
            char c = searchWord[i];
            
            while (left <= right && (products[left].length() <= i || products[left][i] != c)) {
                left++;
            }
            
            while (left <= right && (products[right].length() <= i || products[right][i] != c)) {
                right--;
            }
            
            vector<string> current_suggestions;
            int num_suggestions = min(3, right - left + 1);
            for (int j = 0; j < num_suggestions; j++) {
                current_suggestions.push_back(products[left + j]);
            }
            
            result.push_back(current_suggestions);
        }
        
        return result;
    }
};

int main() {
    vector<string> products = {"mobile","mouse","moneypot","monitor","mousepad"};
    string searchWord = "mouse";
    
    Solution sol;
    vector<vector<string>> res = sol.suggestedProducts(products, searchWord);
    
    cout << "Search Suggestions:\n";
    for (auto& list : res) {
        cout << "[ ";
        for (string s : list) cout << s << " ";
        cout << "]\n";
    }
    /* Output:
       [ mobile moneypot monitor ]
       [ mobile moneypot monitor ]
       [ mouse mousepad ]
       [ mouse mousepad ]
       [ mouse mousepad ]
    */
    
    return 0;
}






















/*
 * Problem: 1268. Search Suggestions System (LeetCode Medium) - **FAANG Search Autocomplete**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে কিছু `products` এর নামের লিস্ট আছে এবং একটি `searchWord` আছে। 
 * ইউজারের প্রতিটি অক্ষর টাইপ করার পর (prefix), সেই প্রিফিক্সের সাথে মিলে এমন সর্বোচ্চ ৩টি প্রোডাক্ট সাজেশন দেখাতে হবে (Lexicographically sorted)।
 * 
 * Optimal Approach (Sorting + Binary Search / Two Pointers):
 * ১. প্রথমে `products` লিস্টকে অ্যালফাবেটিক্যালি সর্ট করব।
 * ২. আমরা `left = 0` এবং `right = n - 1` পয়েন্টার নেব।
 * ৩. ইউজারের টাইপ করা প্রতিটি অক্ষর `c` (at index `i`) এর জন্য:
 *    - `left` কে বাড়াব যতক্ষণ না `products[left]` এর `i`-তম অক্ষরটি `c` এর সমান হয়।
 *    - `right` কে কমাব যতক্ষণ না `products[right]` এর `i`-তম অক্ষরটি `c` এর সমান হয়।
 * ৪. এরপর `left` থেকে শুরু করে সর্বোচ্চ ৩টি প্রোডাক্ট রেজাল্টে পুশ করব (অবশ্যই খেয়াল রাখতে হবে যেন `left <= right` থাকে)।
 * 
 * Time Complexity: O(N log N) সর্টিং + O(M + N) সার্চিং, যেখানে M হলো searchWord এর দৈর্ঘ্য।
 * Space Complexity: O(1) (আউটপুট রেজাল্ট বাদে)।
 */