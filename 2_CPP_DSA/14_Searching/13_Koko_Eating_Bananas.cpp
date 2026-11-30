#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;


class Solution {
private:
    bool canEatInTime(vector<int>& piles, int speed, int h) {
        long long hours = 0; 
        for (int pile : piles) {
            hours += (pile + speed - 1) / speed;
        }
        return hours <= h;
    }

public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int left = 1;
        int right = 0;
        
        for (int pile : piles) {
            right = max(right, pile);
        }
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (canEatInTime(piles, mid, h)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        
        return left;
    }
};

int main() {
    vector<int> piles = {3, 6, 7, 11};
    int h = 8;
    
    Solution sol;
    cout << "Minimum eating speed: " << sol.minEatingSpeed(piles, h) << endl; 
    // Output: 4
    
    return 0;
}



















/*
 * Problem: 875. Koko Eating Bananas (LeetCode Medium) - **FAANG Binary Search on Answer**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কোকোর কাছে কিছু কলার কাঁদি (piles) আছে। `h` ঘন্টার মধ্যে সবগুলো কলা খেতে হবে।
 * কোকো প্রতি ঘন্টায় `k` টি করে কলা খেতে পারে। 
 * যদি একটি কাঁদিতে `k` এর কম কলা থাকে, তবে সে ওই ঘন্টায় ওই কাঁদিটি খেয়ে বসে থাকবে (অন্য কাঁদিতে যাবে না)।
 * সর্বনিম্ন কত `k` (speed) হলে সে `h` ঘন্টার মধ্যে সব কলা শেষ করতে পারবে?
 * 
 * Optimal Approach (Binary Search on Answer Range):
 * ১. `k` (speed) এর রেঞ্জ কত হতে পারে? 
 *    - সর্বনিম্ন 1 (প্রতি ঘন্টায় 1টি কলা)।
 *    - সর্বোচ্চ হতে পারে সবচেয়ে বড় কাঁদির সমান (`max(piles)`), কারণ এর বেশি স্পিড নিলেও সময় আর কমবে না (প্রতি কাঁদিতে ১ ঘন্টাই লাগবে)।
 * ২. আমরা এই রেঞ্জ `[1, max(piles)]` এর ওপর বাইনারি সার্চ চালাব।
 * ৩. একটি `mid` (speed) নেব এবং চেক করব এই স্পিডে তার মোট কত ঘন্টা (`total_hours`) লাগে।
 *    `total_hours = sum(ceil(pile / speed))`
 * ৪. যদি `total_hours <= h` হয়, তার মানে সে এই স্পিডে খেতে পারবে। 
 *    কিন্তু আমরা চাই সর্বনিম্ন স্পিড, তাই বামে খুঁজব (`right = mid`)।
 * ৫. যদি `total_hours > h` হয়, তার মানে স্পিড অনেক কম, তাই ডানে খুঁজব (`left = mid + 1`)।
 * 
 * Time Complexity: O(N log M) - যেখানে N হলো কলার কাঁদির সংখ্যা, M হলো সবচেয়ে বড় কাঁদি।
 * Space Complexity: O(1)
 */