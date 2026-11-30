#include <iostream>
#include <string>
#include <unordered_set>

using namespace std;


class Solution {
public:
    int numJewelsInStones(string jewels, string stones) {
        unordered_set<char> jewelSet(jewels.begin(), jewels.end());
        int jewel_count = 0;
        
        for (char stone : stones) {
            // যদি পাথরটি রত্ন হয়
            if (jewelSet.find(stone) != jewelSet.end()) {
                jewel_count++;
            }
        }
        
        return jewel_count;
    }
};

int main() {
    string jewels = "aA";
    string stones = "aAAbbbb";
    
    Solution sol;
    cout << "Number of Jewels: " << sol.numJewelsInStones(jewels, stones) << endl; 
    // Output: 3 (One 'a' and two 'A's)
    
    return 0;
}























/*
 * Problem: 771. Jewels and Stones (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * দুটি স্ট্রিং দেওয়া আছে: `jewels` (যেখানে প্রতিটি অক্ষর এক একটি রত্ন বা jewel) এবং `stones` (আপনার কাছে থাকা পাথরগুলো)।
 * আপনার `stones` এর মধ্যে কতগুলো `jewels` আছে তা গুনে বের করতে হবে।
 * (Case sensitive: 'a' এবং 'A' আলাদা রত্ন)।
 * 
 * Optimal Approach (Hash Set):
 * ১. `jewels` এর সবগুলো অক্ষরকে একটি Hash Set `jewelSet` এ রাখব। 
 *    (এতে O(1) সময়ে সার্চ করা যাবে যে কোনো পাথর রত্ন কিনা)।
 * ২. এরপর `stones` এর উপর লুপ চালাব।
 * ৩. যদি কোনো পাথর `jewelSet` এ পাওয়া যায়, তবে কাউন্ট ১ বাড়াব।
 * 
 * Time Complexity: O(J + S) - যেখানে J এবং S হলো যথাক্রমে jewels এবং stones এর দৈর্ঘ্য।
 * Space Complexity: O(J) - সেট এর জন্য (সর্বোচ্চ 52 টি ইউনিক অক্ষর হতে পারে)।
 */