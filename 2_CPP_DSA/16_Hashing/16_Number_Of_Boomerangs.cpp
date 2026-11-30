#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;


class Solution {
private:
    // দূরত্বের স্কয়ার বের করার ফাংশন (রুট করার দরকার নেই)
    int getDistanceSquare(vector<int>& p1, vector<int>& p2) {
        int dx = p1[0] - p2[0];
        int dy = p1[1] - p2[1];
        return dx * dx + dy * dy;
    }

public:
    int numberOfBoomerangs(vector<vector<int>>& points) {
        int total_boomerangs = 0;
        int n = points.size();
        
        for (int i = 0; i < n; i++) {
            unordered_map<int, int> distMap;
            
            // i থেকে অন্য সব পয়েন্টের দূরত্ব বের করা
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                
                int distSq = getDistanceSquare(points[i], points[j]);
                distMap[distSq]++;
            }
            
            // বুমেরাং এর সংখ্যা হিসাব করা
            for (auto& entry : distMap) {
                int count = entry.second;
                // যদি একই দূরত্বের count টি পয়েন্ট থাকে, তবে 
                // আমরা তাদের মধ্যে থেকে 2টি বেছে নিতে পারি (Permutation: count * (count - 1))
                if (count > 1) {
                    total_boomerangs += count * (count - 1);
                }
            }
        }
        
        return total_boomerangs;
    }
};

int main() {
    vector<vector<int>> points = {{0, 0}, {1, 0}, {2, 0}};
    
    Solution sol;
    cout << "Total Boomerangs: " << sol.numberOfBoomerangs(points) << endl; 
    // Output: 2 
    // (Boomerangs are [[1,0],[0,0],[2,0]] and [[1,0],[2,0],[0,0]])
    
    return 0;
}




























/*
 * Problem: 447. Number of Boomerangs (LeetCode Medium) - **FAANG Distance Hashing**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কিছু পয়েন্ট `(x, y)` দেওয়া আছে। 
 * একটি বুমেরাং (Boomerang) হলো ৩টি পয়েন্টের সেট `(i, j, k)` 
 * যেন পয়েন্ট `i` থেকে `j` এর দূরত্ব এবং `i` থেকে `k` এর দূরত্ব সমান হয়। (অর্ডার ম্যাটার করে)।
 * মোট কতগুলো বুমেরাং আছে তা বের করতে হবে।
 * 
 * Optimal Approach (Hash Map for Distance Counting):
 * ১. প্রতিটি পয়েন্ট `i` এর জন্য আমরা অন্য সব পয়েন্ট `j` এর দূরত্ব বের করব।
 * ২. একটি Hash Map `distMap` এ সেভ করব: `{distance : count}`।
 *    (দূরত্বের ক্ষেত্রে রুট (sqrt) না করে শুধু x^2 + y^2 সেভ করব, এতে ফ্লোটিং পয়েন্ট প্রিসিশন ইস্যু হবে না)।
 * ৩. যদি একটি নির্দিষ্ট দূরত্ব `d`, `count` বার পাওয়া যায়, তবে তাদের মধ্যে যেকোনো দুটিকে 
 *    পারমিউটেশন (Permutation) করে বুমেরাং বানানো যায়।
 *    সূত্র: `count * (count - 1)` (কারণ অর্ডার ম্যাটার করে, nP2)।
 * ৪. প্রতিটি পয়েন্ট `i` এর জন্য ম্যাপ ক্লিয়ার করে আবার হিসেব করতে হবে।
 * 
 * Time Complexity: O(N^2) - দুটি নেস্টেড লুপ।
 * Space Complexity: O(N) - ম্যাপের জন্য।
 */