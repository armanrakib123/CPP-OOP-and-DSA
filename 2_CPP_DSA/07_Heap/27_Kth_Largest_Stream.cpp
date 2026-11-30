#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class KthLargest {
private:
    priority_queue<int, vector<int>, greater<int>> minHeap;
    int k;

public:
    KthLargest(int k, vector<int>& nums) {
        this->k = k;
        for (int num : nums) {
            add(num);
        }
    }
    
    int add(int val) {
        minHeap.push(val); // নতুন মান হিপে দেওয়া
        
        // সাইজ K এর বেশি হলে ছোট মান বাদ দেওয়া
        if (minHeap.size() > k) {
            minHeap.pop();
        }
        
        // টপ এলিমেন্টটি K-তম বড়
        return minHeap.top();
    }
};

int main() {
    int k = 3;
    vector<int> nums = {4, 5, 8, 2};
    KthLargest* obj = new KthLargest(k, nums);
    
    cout << "Add 3, 3rd Largest: " << obj->add(3) << endl;   // Output: 4 (stream: [2,3,4,5,8])
    cout << "Add 5, 3rd Largest: " << obj->add(5) << endl;   // Output: 5 (stream: [2,3,4,5,5,8])
    cout << "Add 10, 3rd Largest: " << obj->add(10) << endl; // Output: 5 (stream: [2,3,4,5,5,8,10])
    cout << "Add 9, 3rd Largest: " << obj->add(9) << endl;   // Output: 8 (stream: [2,3,4,5,5,8,9,10])
    
    delete obj;
    return 0;
}























/*
 * Problem: 703. Kth Largest Element in a Stream (LeetCode Easy) - **FAANG Very Common**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি স্ট্রিমে ডেটা আসছে এবং যেকোনো মুহূর্তে আমাদের K-তম সবচেয়ে বড় এলিমেন্টটি জানাতে হবে।
 * 
 * Optimal Approach (Min-Heap):
 * "Top K Elements" বা "Kth Largest" এর জন্য সবসময় সাইজ `K` এর একটি Min-Heap সবচেয়ে পারফেক্ট।
 * ১. কনস্ট্রাক্টরে আমরা অ্যারের সব মান হিপে পুশ করব। 
 * ২. যদি হিপের সাইজ K এর বেশি হয়ে যায়, আমরা টপ (সবচেয়ে ছোট) পপ করে দেব। ফলে হিপে শুধু বড় K টি এলিমেন্ট থাকবে।
 * ৩. `add(val)` কল করার সময়:
 *    - নতুন মানটি হিপে পুশ করব।
 *    - সাইজ K এর বেশি হলে পপ করব।
 *    - হিপের টপ এলিমেন্টটিই হবে আমাদের K-তম সবচেয়ে বড় মান।
 * 
 * Time Complexity: Constructor -> O(N log K), Add -> O(log K)
 * Space Complexity: O(K) - Min-Heap এর সাইজ।
 */