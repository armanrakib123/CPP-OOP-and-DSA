#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


class Solution {
private:
    static bool compare(vector<int>& a, vector<int>& b) {
        return a[1] < b[1]; // lastDay অনুযায়ী সাজানো
    }

public:
    int scheduleCourse(vector<vector<int>>& courses) {
        sort(courses.begin(), courses.end(), compare);
        
        priority_queue<int> maxHeap;
        int time = 0;
        
        for (auto& course : courses) {
            int duration = course[0];
            int lastDay = course[1];
            
            // কোর্সটি ট্রাই করা
            time += duration;
            maxHeap.push(duration);
            
            // যদি ডেডলাইন পার হয়ে যায়, সবচেয়ে বড় কোর্সের সময়টা বাদ দেওয়া
            if (time > lastDay) {
                time -= maxHeap.top();
                maxHeap.pop();
            }
        }
        
        // হিপে যতগুলো কোর্স আছে, ঠিক ততগুলোই করতে পারব
        return maxHeap.size();
    }
};

int main() {
    vector<vector<int>> courses = {
        {100, 200},
        {200, 1300},
        {1000, 1250},
        {2000, 3200}
    };
    
    Solution sol;
    cout << "Max Courses Scheduled: " << sol.scheduleCourse(courses) << endl; 
    // Output: 3 
    
    return 0;
}

























/*
 * Problem: 630. Course Schedule III (LeetCode Hard) - **FAANG Important**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বেশ কয়েকটি কোর্স দেওয়া আছে, প্রতিটির `{duration, lastDay}` আছে।
 * কোর্সটি অবশ্যই `lastDay` এর আগে শেষ করতে হবে। একসাথে দুটি কোর্স করা যাবে না।
 * আমাদের সর্বোচ্চ কতগুলো কোর্স সম্পূর্ণ করা সম্ভব তা বের করতে হবে।
 * 
 * Optimal Approach (Sorting + Max-Heap):
 * ১. প্রথমে কোর্সগুলোকে তাদের ডেডলাইন (lastDay) অনুযায়ী ছোট থেকে বড় সাজাব (Greedy approach: যে কোর্সের ডেডলাইন আগে, সেটি আগে করার চেষ্টা করব)।
 * ২. একটি Max-Heap এ আমরা যে কোর্সগুলো নির্বাচন করেছি, তাদের duration (সময়কাল) রাখব।
 * ৩. আমরা একটি `time` ভ্যারিয়েবল রাখব যা এ পর্যন্ত মোট কত সময় লেগেছে তা ট্র্যাক করবে।
 * ৪. প্রতিটি কোর্সের জন্য:
 *    - আমরা কোর্সটি নিয়ে নেব (time += duration, এবং হিপে duration পুশ করব)।
 *    - যদি দেখা যায় যে কোর্সটি নেওয়ার পর আমরা ডেডলাইন পার করে ফেলেছি (`time > lastDay`),
 *      তবে আমরা হিপ থেকে সবচেয়ে বেশি সময় নেওয়া (longest duration) কোর্সটি বাদ দিয়ে দেব (time -= maxHeap.top(), pop)।
 *      (এতে করে আমাদের মোট সময় কমে যাবে কিন্তু মোট কোর্সের সংখ্যা এক সমানই থাকবে, কারণ আমরা একটি নিয়েছি এবং একটি বাদ দিয়েছি। ভবিষ্যতে অন্য কোর্সের জন্য সময় বাঁচবে)।
 * ৫. সবশেষে হিপের সাইজই হবে সর্বোচ্চ কোর্স সংখ্যা।
 * 
 * Time Complexity: O(N log N) - Sorting + Heap Operations.
 * Space Complexity: O(N) - Max-Heap এর জন্য।
 */