#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class Solution {
public:
    int minRefuelStops(int target, int startFuel, vector<vector<int>>& stations) {
        priority_queue<int> maxHeap;
        int fuel = startFuel; // current max distance we can reach
        int stops = 0;
        int i = 0;
        
        // টার্গেটে না পৌঁছানো পর্যন্ত
        while (fuel < target) {
            // নাগালের মধ্যে থাকা সব স্টেশনের তেল হিপে পুশ করা
            while (i < stations.size() && stations[i][0] <= fuel) {
                maxHeap.push(stations[i][1]); // ফুয়েল অ্যামাউন্ট পুশ করা
                i++;
            }
            
            // যদি নাগালের মধ্যে আর কোনো স্টেশন না থাকে এবং টার্গেটে পৌঁছাতে না পারি
            if (maxHeap.empty()) {
                return -1;
            }
            
            // সবচেয়ে বেশি তেল ওয়ালা স্টেশনের তেল ব্যবহার করা
            fuel += maxHeap.top();
            maxHeap.pop();
            stops++; // একবার তেল নেওয়া হলো
        }
        
        return stops;
    }
};

int main() {
    int target = 100, startFuel = 10;
    vector<vector<int>> stations = {{10, 60}, {20, 30}, {30, 30}, {60, 40}};
    
    Solution sol;
    cout << "Minimum Refueling Stops: " << sol.minRefuelStops(target, startFuel, stations) << endl; 
    // Output: 2 
    // (Start with 10. Stop at dist 10, fill 60 -> Fuel 70. Go to 60, fill 40 -> Fuel 110. Reach 100.)
    
    return 0;
}



















/*
 * Problem: 871. Minimum Number of Refueling Stops (LeetCode Hard) - **FAANG Hard**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি গাড়ি `startFuel` নিয়ে গন্তব্যে (`target`) যাচ্ছে। পথে কিছু গ্যাস স্টেশন আছে, প্রতিটিতে কতটুকু তেল আছে তা দেওয়া আছে।
 * আমাদের সর্বনিম্ন কতগুলো স্টেশনে থেমে তেল নিতে হবে তা বের করতে হবে।
 * 
 * Optimal Approach (Greedy + Max-Heap):
 * এটি অনেকটা "Furthest Building You Can Reach" এর মতো। 
 * ১. আমরা গাড়ি চালাব। বর্তমান তেলের পরিমণই হলো আমরা সর্বোচ্চ কতদূর (current_reachable_distance) যেতে পারি।
 * ২. পথে যতগুলো স্টেশন পাব যাদের দূরত্ব আমাদের নাগালের মধ্যে, আমরা সেই স্টেশনের তেলের পরিমাণগুলো একটি Max-Heap এ জমিয়ে রাখব 
 *    (ধরে নিচ্ছি যে আমরা এগুলো পরে প্রয়োজন হলে ব্যবহার করব)।
 * ৩. যখন আমরা এমন কোনো স্টেশনে বা টার্গেটে পৌঁছাব যা আমাদের বর্তমান তেলের চেয়ে দূরে, তখন আমরা তেল ফুরিয়ে ফেলেছি।
 * ৪. তখন আমরা Max-Heap থেকে সবচেয়ে বেশি তেল ওয়ালা স্টেশনের তেল আমাদের গাড়িতে ভরব (fuel += maxHeap.top()) এবং স্টপের সংখ্যা ১ বাড়াব। 
 *    এতে আমরা সবচেয়ে কম স্টপে বেশি দূর যেতে পারব।
 * ৫. যদি হিপ খালি হয়ে যায় এবং আমরা তখনও টার্গেটে পৌঁছাতে না পারি, তবে -1 রিটার্ন করব।
 * 
 * Time Complexity: O(N log N) - N হলো স্টেশনের সংখ্যা।
 * Space Complexity: O(N) - Max-Heap এর জন্য।
 */