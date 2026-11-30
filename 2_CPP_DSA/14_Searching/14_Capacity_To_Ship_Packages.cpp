#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;


class Solution {
private:
    bool canShip(vector<int>& weights, int capacity, int days) {
        int days_needed = 1;
        int current_weight = 0;
        
        for (int weight : weights) {
            if (current_weight + weight > capacity) {
                days_needed++; 
                current_weight = weight; 
            } else {
                current_weight += weight;
            }
        }
        
        return days_needed <= days;
    }

public:
    int shipWithinDays(vector<int>& weights, int days) {
        int left = 0;
        int right = 0;
        
        for (int weight : weights) {
            left = max(left, weight);
            right += weight;   
        }
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (canShip(weights, mid, days)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        
        return left;
    }
};

int main() {
    vector<int> weights = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int days = 5;
    
    Solution sol;
    cout << "Minimum Ship Capacity: " << sol.shipWithinDays(weights, days) << endl; 
    // Output: 15
    
    return 0;
}






















/*
 * Problem: 1011. Capacity To Ship Packages Within D Days (LeetCode Medium) - **FAANG Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু প্যাকেজের ওজন `weights` দেওয়া আছে। একটি জাহাজে করে এই প্যাকেজগুলো `days` দিনের মধ্যে ডেলিভারি করতে হবে।
 * প্যাকেজগুলো যে অর্ডারে আছে সেভাবেই লোড করতে হবে। জাহাজের সর্বনিম্ন ক্যাপাসিটি (capacity) কত হতে হবে?
 * 
 * Optimal Approach (Binary Search on Answer Range):
 * এটি হুবহু Koko Eating Bananas এর মতো "Binary Search on Answer" প্যাটার্ন।
 * ১. জাহাজের ক্যাপাসিটি রেঞ্জ কত?
 *    - সর্বনিম্ন: সবচেয়ে ভারী প্যাকেজটির সমান (`max(weights)`)। কারণ এর চেয়ে কম হলে ওই প্যাকেজটি কখনোই জাহাজে উঠবে না।
 *    - সর্বোচ্চ: সবগুলো প্যাকেজের ওজনের যোগফল (`sum(weights)`)। যদি জাহাজ এত বড় হয়, তবে ১ দিনেই সব নিয়ে যাওয়া যাবে।
 * ২. এই রেঞ্জের ওপর বাইনারি সার্চ চালাব। 
 * ৩. একটি `mid` (capacity) নেব এবং `canShip(mid)` ফাংশন দিয়ে চেক করব এই ক্যাপাসিটিতে `days` দিনে সব প্যাকেজ পাঠানো যায় কিনা।
 * ৪. যদি যায়, তবে ক্যাপাসিটি আরও কমানোর চেষ্টা করব (`right = mid`)।
 * ৫. না গেলে, ক্যাপাসিটি বাড়াতে হবে (`left = mid + 1`)।
 * 
 * Time Complexity: O(N log(Sum - Max)) 
 * Space Complexity: O(1)
 */