#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;


class Solution {
public:
    int minMovesToSeat(vector<int>& seats, vector<int>& students) {
        // দুটি অ্যারেকেই সর্ট করা
        sort(seats.begin(), seats.end());
        sort(students.begin(), students.end());
        
        int total_moves = 0;
        
        // i-তম স্টুডেন্টকে i-তম সিটে বসানো
        for (int i = 0; i < seats.size(); i++) {
            total_moves += abs(seats[i] - students[i]);
        }
        
        return total_moves;
    }
};

int main() {
    vector<int> seats = {3, 1, 5};
    vector<int> students = {2, 7, 4};
    
    Solution sol;
    cout << "Minimum Moves: " << sol.minMovesToSeat(seats, students) << endl; 
    // Output: 4
    // (Sorted seats: [1, 3, 5], Sorted students: [2, 4, 7])
    // Moves: |1-2| + |3-4| + |5-7| = 1 + 1 + 2 = 4
    
    return 0;
}
























/*
 * Problem: 2037. Minimum Number of Moves to Seat Everyone (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু সিটের পজিশন `seats` এবং কিছু স্টুডেন্টের পজিশন `students` দেওয়া আছে।
 * প্রত্যেক স্টুডেন্টকে একটি সিটে বসাতে হবে। এক পজিশন মুভ করতে 1 খরচ হয়। 
 * সবাইকে বসাতে সর্বনিম্ন কত মুভ (moves) লাগবে? 
 * 
 * Optimal Approach (Greedy + Sorting):
 * ১. সবচেয়ে ভালো উপায় হলো, যে স্টুডেন্ট যে সিটের সবচেয়ে কাছে আছে তাকে সেখানে বসানো।
 * ২. এর জন্য আমরা `seats` এবং `students` দুটি অ্যারেকেই ছোট থেকে বড় সর্ট করব।
 * ৩. এরপর `i`-তম স্টুডেন্টকে `i`-তম সিটে বসাব।
 * ৪. মোট মুভ হবে: `sum(abs(seats[i] - students[i]))`।
 * 
 * Time Complexity: O(N log N) - সর্টিং এর জন্য।
 * Space Complexity: O(1) (বা O(log N) সর্টিং এর জন্য)।
 */