#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
private:
    bool canMake(vector<int>& bloomDay, int m, int k, int day) {
        int bouquets = 0;
        int adjacent_flowers = 0;
        
        for (int bDay : bloomDay) {
            if (bDay <= day) {
                adjacent_flowers++;
                if (adjacent_flowers == k) {
                    bouquets++;
                    adjacent_flowers = 0; 
                }
            } 
            else {
                adjacent_flowers = 0;
            }
        }
        
        return bouquets >= m;
    }

public:
    int minDays(vector<int>& bloomDay, int m, int k) {

        long long required_flowers = (long long)m * k;
        if (bloomDay.size() < required_flowers) {
            return -1;
        }
        
        int left = *min_element(bloomDay.begin(), bloomDay.end());
        int right = *max_element(bloomDay.begin(), bloomDay.end());
        int ans = -1;
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            
            if (canMake(bloomDay, m, k, mid)) {
                ans = mid;       
                right = mid - 1; 
            } else {
                left = mid + 1;  
            }
        }
        
        return ans;
    }
};

int main() {
    vector<int> bloomDay = {1, 10, 3, 10, 2};
    int m = 3, k = 1;
    
    Solution sol;
    cout << "Min days to make " << m << " bouquets: " << sol.minDays(bloomDay, m, k) << endl; 
    // Output: 3
    
    return 0;
}


























/*
 * Problem: 1482. Minimum Days to Make m Bouquets (LeetCode Medium) - **FAANG Binary Search**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আপনার কাছে কিছু ফুল ফোটার দিনের তালিকা `bloomDay` আছে। 
 * আপনাকে `m` টি তোড়া (bouquets) বানাতে হবে। প্রতিটি তোড়ায় ঠিক `k` টি *পাশাপাশি* (adjacent) ফুল থাকতে হবে।
 * সর্বনিম্ন কত দিন অপেক্ষা করলে আপনি `m` টি তোড়া বানাতে পারবেন?
 * 
 * Optimal Approach (Binary Search on Answer):
 * ১. প্রথমে চেক করব: মোট ফুল কি `m * k` এর সমান বা বেশি? যদি কম হয়, তবে তোড়া বানানো অসম্ভব, রিটার্ন -1।
 * ২. দিনের রেঞ্জ: 
 *    - সর্বনিম্ন: `min(bloomDay)`
 *    - সর্বোচ্চ: `max(bloomDay)`
 * ৩. এই রেঞ্জের ওপর বাইনারি সার্চ চালাব। `mid` কে ধরে নেব সম্ভাব্য দিন।
 * ৪. `canMake()` ফাংশন দিয়ে চেক করব: `mid` দিনে কি আমি `m` টি তোড়া বানাতে পারি?
 *    - অ্যারের ওপর লুপ চালাব। যদি কোনো ফুল `mid` দিনে ফুটে থাকে (`bloomDay[i] <= mid`), তবে তাকে তোড়ায় নেব (`adjacent++`)।
 *    - যদি `adjacent == k` হয়, তবে একটি তোড়া বানানো শেষ (`bouquets++`, `adjacent = 0`)।
 *    - যদি কোনো ফুল না ফুটে থাকে, তবে ধারাবাহিকতা (adjacency) ভেঙে যাবে, তাই `adjacent = 0`।
 * ৫. যদি `bouquets >= m` হয়, তবে এই দিনে সম্ভব। আরও কম দিনে সম্ভব কিনা দেখতে `right = mid`।
 * ৬. সম্ভব না হলে `left = mid + 1`।
 * 
 * Time Complexity: O(N log(Max - Min))
 * Space Complexity: O(1)
 */