#include <iostream>
#include <vector>
#include <queue>

using namespace std;


class KthLargest {
private:
    int k;
    priority_queue<int, vector<int>, greater<int>> minHeap; // Min-Heap

public:
    KthLargest(int k, vector<int>& nums) {
        this->k = k;
        // শুরুতে অ্যারের সব ডেটা পুশ করা
        for (int num : nums) {
            add(num);
        }
    }
    
    int add(int val) {
        minHeap.push(val);
        
        // সাইজ k এর বেশি হলে ছোট ভ্যালু পপ করে ফেলা
        if (minHeap.size() > k) {
            minHeap.pop();
        }
        
        // Heap এর টপই হলো K-th largest
        return minHeap.top();
    }
};

int main() {
    vector<int> nums = {4, 5, 8, 2};
    KthLargest* kthLargest = new KthLargest(3, nums);
    
    cout << "Add 3: " << kthLargest->add(3) << endl;   // Output: 4 (Top 3: [8, 5, 4])
    cout << "Add 5: " << kthLargest->add(5) << endl;   // Output: 5 (Top 3: [8, 5, 5])
    cout << "Add 10: " << kthLargest->add(10) << endl; // Output: 5 (Top 3: [10, 8, 5])
    
    delete kthLargest;
    return 0;
}






















/*
 * Problem: 703. Kth Largest Element in a Stream (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ডেটা স্ট্রিমে নতুন নতুন সংখ্যা আসবে। 
 * যেকোনো মুহূর্তে স্ট্রিমের মধ্যে 'k'-তম সবচেয়ে বড় (Kth Largest) সংখ্যাটি বের করতে হবে।
 * 
 * Optimal Approach (Min-Heap / Priority Queue):
 * সবচেয়ে বড় k টি সংখ্যা সেভ করে রাখার জন্য Min-Heap সবচেয়ে ভালো।
 * আমরা একটি Min-Heap (Priority Queue) মেইনটেইন করব যার সাইজ হবে ঠিক 'k'।
 * - যখন নতুন সংখ্যা আসবে, আমরা সেটি Heap এ পুশ করব।
 * - যদি Heap এর সাইজ 'k' এর চেয়ে বড় হয়ে যায়, তবে আমরা সবচেয়ে ছোট এলিমেন্টটি (top) পপ করে দেব।
 * এর ফলে Heap এ সবসময় সবচেয়ে বড় 'k' টি সংখ্যাই থাকবে।
 * আর Min-Heap এর টপে (top) থাকবে এই 'k' টি সংখ্যার মধ্যে সবচেয়ে ছোটটি, অর্থাৎ এটিই হলো Kth Largest এলিমেন্ট!
 * 
 * Time Complexity: O(log k) - প্রতিটি নতুন এলিমেন্ট পুশ করার জন্য।
 * Space Complexity: O(k) - Heap এর জন্য।
 */