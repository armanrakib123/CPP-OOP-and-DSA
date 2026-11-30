#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int maximumUnits(vector<vector<int>>& boxTypes, int truckSize) {
        // ইউনিট পার বক্স অনুযায়ী বড় থেকে ছোট সর্ট
        sort(boxTypes.begin(), boxTypes.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] > b[1];
        });
        
        int totalUnits = 0;
        
        for (auto& box : boxTypes) {
            int numBoxes = box[0];
            int unitsPerBox = box[1];
            
            // ট্রাকে জায়গা অনুযায়ী যতগুলো বক্স নেওয়া যায়
            int boxesToTake = min(truckSize, numBoxes);
            
            totalUnits += boxesToTake * unitsPerBox;
            truckSize -= boxesToTake; // ট্রাকের জায়গা কমল
            
            // যদি ট্রাক পূর্ণ হয়ে যায়, তবে লুপ ব্রেক
            if (truckSize == 0) break;
        }
        
        return totalUnits;
    }
};

int main() {
    vector<vector<int>> boxTypes = {{1, 3}, {2, 2}, {3, 1}};
    int truckSize = 4;
    
    Solution sol;
    cout << "Maximum Units: " << sol.maximumUnits(boxTypes, truckSize) << endl; 
    // Output: 8 
    // (Take 1 box of 3 units, then 2 boxes of 2 units, then 1 box of 1 unit. Total = 3 + 4 + 1 = 8)
    
    return 0;
}




















/*
 * Problem: 1710. Maximum Units on a Truck (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু বক্সের ধরন দেওয়া আছে। `boxTypes[i] = [numberOfBoxes_i, numberOfUnitsPerBox_i]`।
 * আপনার কাছে একটি ট্রাক আছে যার বক্সের ধারণক্ষমতা `truckSize`।
 * সর্বোচ্চ কত ইউনিট (Units) ট্রাকে বোঝাই করা সম্ভব?
 * 
 * Optimal Approach (Fractional Knapsack Variation / Greedy):
 * এটি ক্লাসিক "Fractional Knapsack" প্রবলেমের মতোই, তবে এখানে বক্স ভাঙা যায় না, কিন্তু বক্সের সংখ্যা নির্দিষ্ট।
 * ১. বেশি ইউনিট পেতে হলে, আমাদের এমন বক্স আগে নিতে হবে যেগুলোতে বেশি ইউনিট থাকে।
 * ২. তাই `boxTypes` কে `numberOfUnitsPerBox` অনুযায়ী বড় থেকে ছোট (Descending) সর্ট করব।
 * ৩. এরপর ট্রাকের জায়গা থাকা সাপেক্ষে বক্স নিতে থাকব।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(1) (বা O(log N) সর্টিং এর জন্য)।
 */