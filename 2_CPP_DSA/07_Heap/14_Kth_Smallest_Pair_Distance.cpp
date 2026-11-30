#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
private:
    // mid দূরত্বের চেয়ে ছোট বা সমান কতগুলো পেয়ার আছে তা গোনা
    int countPairsWithMaxDistance(vector<int>& nums, int maxDist) {
        int count = 0;
        int left = 0;
        
        for (int right = 0; right < nums.size(); right++) {
            // যদি দূরত্ব বেশি হয়ে যায়, তবে left কে সরাব
            while (nums[right] - nums[left] > maxDist) {
                left++;
            }
            // বর্তমান right এর জন্য ভ্যালিড পেয়ার সংখ্যা
            count += (right - left);
        }
        
        return count;
    }

public:
    int smallestDistancePair(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        
        int low = 0;
        int high = nums.back() - nums.front();
        
        while (low < high) {
            int mid = low + (high - low) / 2;
            
            // mid দূরত্বের চেয়ে ছোট বা সমান কতগুলো পেয়ার আছে
            int count = countPairsWithMaxDistance(nums, mid);
            
            if (count >= k) {
                high = mid; // আরও ছোট রেঞ্জ খুঁজব
            } else {
                low = mid + 1; // দূরত্ব বাড়াব
            }
        }
        
        return low;
    }
};

int main() {
    vector<int> nums = {1, 3, 1};
    int k = 1;
    
    Solution sol;
    cout << "Kth Smallest Pair Distance: " << sol.smallestDistancePair(nums, k) << endl; 
    // Output: 0 (Pairs: (1,1)->0, (1,3)->2, (3,1)->2. Sorted: 0, 2, 2. K=1 is 0)
    
    return 0;
}





















/*
 * Problem: 719. Find K-th Smallest Pair Distance (LeetCode Hard) - **FAANG Hard**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে। অ্যারের যেকোনো দুটি উপাদানের পার্থক্যের (absolute difference) মানকে "Pair Distance" বলে।
 * আমাদের এমন সব পেয়ার ডিসট্যান্সের মধ্যে K-তম সবচেয়ে ছোট পেয়ার ডিসট্যান্সটি খুঁজে বের করতে হবে।
 * 
 * Note on Approach:
 * এটি Heap মডিউলে থাকলেও Heap দিয়ে (K সাইজের হিপ বা সব পেয়ার হিপে পুশ করা) সমাধান করলে টাইম লিমিট এক্সিড (TLE) হবে (কারণ N^2 পেয়ার হতে পারে)।
 * তাই এটার সবচেয়ে অপ্টিমাল সলিউশন হলো **Binary Search + Two Pointers** (অথবা Sliding Window)। 
 * হিপের সীমাবদ্ধতা বোঝাতে এই প্রবলেমটি এখানে রাখা হয়েছে।
 * 
 * Binary Search Approach:
 * ১. প্রথমে অ্যারেটি সর্ট করব। 
 * ২. সবচেয়ে ছোট দূরত্ব `low = 0` এবং সবচেয়ে বড় দূরত্ব `high = nums[n-1] - nums[0]`।
 * ৩. Binary Search ব্যবহার করে একটি `mid` (দূরত্ব) ধরব।
 * ৪. Two Pointers ব্যবহার করে গুনব যে কতগুলো পেয়ারের দূরত্ব `mid` এর চেয়ে ছোট বা সমান।
 * ৫. যদি কাউন্ট >= k হয়, তবে `high = mid` (আরও ছোট দূরত্ব খুঁজব)। অন্যথায় `low = mid + 1`।
 * 
 * Time Complexity: O(N log N + N log(Max_Distance))
 * Space Complexity: O(1)
 */