#include <iostream>
#include <queue>
#include <vector>

using namespace std;


class MedianFinder {
private:
    priority_queue<int> maxHeap; // ছোট অর্ধেকের জন্য
    priority_queue<int, vector<int>, greater<int>> minHeap; // বড় অর্ধেকের জন্য

public:
    MedianFinder() {}
    
    void addNum(int num) {
        // স্টেপ ১: প্রথমে ম্যাক্স-হিপে পুশ করা
        maxHeap.push(num);
        
        // স্টেপ ২: ম্যাক্স-হিপের সবচেয়ে বড় মানটিকে মিন-হিপে পাঠিয়ে ব্যালেন্স করা
        minHeap.push(maxHeap.top());
        maxHeap.pop();
        
        // স্টেপ ৩: ম্যাক্স-হিপের সাইজ সবসময় মিন-হিপের সমান বা ১ বেশি রাখা
        if (minHeap.size() > maxHeap.size()) {
            maxHeap.push(minHeap.top());
            minHeap.pop();
        }
    }
    
    double findMedian() {
        if (maxHeap.size() > minHeap.size()) {
            return maxHeap.top(); // বিজোড় উপাদান থাকলে ম্যাক্স-হিপের টপ
        } else {
            return (maxHeap.top() + minHeap.top()) / 2.0; // জোড় হলে উভয়ের গড়
        }
    }
};

int main() {
    MedianFinder medianFinder;
    medianFinder.addNum(1);    // arr = [1]
    medianFinder.addNum(2);    // arr = [1, 2]
    cout << "Median: " << medianFinder.findMedian() << endl; // Output: 1.5
    medianFinder.addNum(3);    // arr = [1, 2, 3]
    cout << "Median: " << medianFinder.findMedian() << endl; // Output: 2.0
    
    return 0;
}

























/*
 * Problem: 295. Find Median from Data Stream (LeetCode Hard) - **FAANG System Design Classic**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ডেটা স্ট্রিমে পর পর নাম্বার আসছে। যেকোনো মুহূর্তে আমাদের এ পর্যন্ত আসা নাম্বারগুলোর মিডিয়ান (Median) বের করতে হবে।
 * মিডিয়ান হলো সর্ট করা ডেটার মাঝের মান। 
 * 
 * Optimal Approach (Two Heaps):
 * আমরা ডেটাকে দুটি অংশে ভাগ করব:
 * ১. Max-Heap (`leftHalf`): এটি ছোট অর্ধেক সংখ্যাগুলো রাখবে (যাতে আমরা ছোট অর্ধেকের সবচেয়ে বড়টি দ্রুত পাই)।
 * ২. Min-Heap (`rightHalf`): এটি বড় অর্ধেক সংখ্যাগুলো রাখবে (যাতে আমরা বড় অর্ধেকের সবচেয়ে ছোটটি দ্রুত পাই)।
 * 
 * ব্যালেন্সিং রুল:
 * - সব নতুন নাম্বার প্রথমে Max-Heap এ যাবে। 
 * - তারপর Max-Heap এর টপ এলিমেন্ট (যা ছোট অর্ধেকের সবচেয়ে বড়) Min-Heap এ ট্রান্সফার করব, যাতে অর্ডার ঠিক থাকে।
 * - যদি Min-Heap এর সাইজ Max-Heap এর চেয়ে বড় হয়ে যায়, তবে Min-Heap থেকে একটি উপাদান আবার Max-Heap এ ফেরত পাঠাব। 
 * (এর ফলে Max-Heap এর সাইজ সবসময় Min-Heap এর সমান বা ১ বেশি থাকবে)।
 * 
 * Median বের করা:
 * - যদি সাইজ সমান হয়, তবে মিডিয়ান হলো (Max-Heap top + Min-Heap top) / 2.0
 * - যদি সাইজ অসমান হয় (মানে মোট উপাদান বিজোড়), তবে মিডিয়ান হলো Max-Heap এর top।
 * 
 * Time Complexity: Add Num -> O(log N), Find Median -> O(1)
 * Space Complexity: O(N)
 */