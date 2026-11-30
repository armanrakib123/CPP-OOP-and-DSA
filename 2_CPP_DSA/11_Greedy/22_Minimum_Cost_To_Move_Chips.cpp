#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


class Solution {
public:
    int minCostToMoveChips(vector<int>& position) {
        int even_count = 0;
        int odd_count = 0;
        
        for (int p : position) {
            if (p % 2 == 0) {
                even_count++;
            } else {
                odd_count++;
            }
        }
        
        // ছোট স্তূপটিকে সরাতে হবে
        return min(even_count, odd_count);
    }
};

int main() {
    vector<int> position = {1, 2, 3};
    
    Solution sol;
    cout << "Min Cost: " << sol.minCostToMoveChips(position) << endl; 
    // Output: 1 (Move 1 to 3 with cost 0, move 2 to 3 with cost 1)
    
    return 0;
}
























/*
 * Problem: 1217. Minimum Cost to Move Chips to The Same Position (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু চিপস (chips) বিভিন্ন পজিশনে রাখা আছে। 
 * আপনি একটি চিপকে ২ ঘর ডানে বা ২ ঘর বামে সরাতে পারেন বিনা খরচে (Cost = 0)।
 * কিন্তু ১ ঘর ডানে বা ১ ঘর বামে সরাতে Cost = 1 লাগবে।
 * সবগুলো চিপকে একই পজিশনে আনতে সর্বনিম্ন কত খরচ হবে?
 * 
 * Optimal Approach (Greedy / Math):
 * ১. যেহেতু ২ ঘর সরাতে কোনো খরচ নেই, এর মানে হলো:
 *    - যেকোনো জোড় (even) পজিশনের চিপকে অন্য যেকোনো জোড় পজিশনে সরাতে খরচ 0।
 *    - যেকোনো বিজোড় (odd) পজিশনের চিপকে অন্য যেকোনো বিজোড় পজিশনে সরাতে খরচ 0।
 * ২. তাই আমরা সবগুলো জোড় পজিশনের চিপকে একটি জোড় পজিশনে (ধরি পজিশন 0) নিয়ে আসব (খরচ 0)।
 * ৩. সবগুলো বিজোড় পজিশনের চিপকে একটি বিজোড় পজিশনে (ধরি পজিশন 1) নিয়ে আসব (খরচ 0)।
 * ৪. এখন আমাদের কাছে ২ স্তূপ চিপ আছে: একটি জোড় পজিশনে, একটি বিজোড় পজিশনে।
 * ৫. এখন শুধু ছোট স্তূপটিকে ১ ঘর সরিয়ে বড় স্তূপের সাথে মিলিয়ে দিতে হবে।
 *    খরচ হবে ছোট স্তূপের চিপ সংখ্যার সমান।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(1)
 */