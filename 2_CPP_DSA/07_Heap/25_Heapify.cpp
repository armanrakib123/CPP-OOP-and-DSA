#include <iostream>
#include <vector>

using namespace std;


class CustomMinHeap {
private:
    vector<int> heap;

    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return (2 * i) + 1; }
    int rightChild(int i) { return (2 * i) + 2; }

    void heapifyUp(int i) {
        // যতক্ষণ রুট পর্যন্ত না পৌঁছাই এবং বর্তমান মান প্যারেন্টের চেয়ে ছোট হয়
        while (i != 0 && heap[parent(i)] > heap[i]) {
            swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

    void heapifyDown(int i) {
        int smallest = i;
        int left = leftChild(i);
        int right = rightChild(i);
        int n = heap.size();

        if (left < n && heap[left] < heap[smallest])
            smallest = left;
        if (right < n && heap[right] < heap[smallest])
            smallest = right;

        if (smallest != i) {
            swap(heap[i], heap[smallest]);
            heapifyDown(smallest);
        }
    }

public:
    void push(int val) {
        heap.push_back(val);
        int index = heap.size() - 1;
        heapifyUp(index);
    }

    void pop() {
        if (heap.empty()) return;
        
        // শেষের এলিমেন্টটি রুটে আনা এবং সাইজ কমানো
        heap[0] = heap.back();
        heap.pop_back();
        
        // রুটকে সঠিক পজিশনে নামানো
        if (!heap.empty()) {
            heapifyDown(0);
        }
    }

    int top() {
        if (heap.empty()) return -1; // Error code
        return heap[0];
    }
    
    bool empty() {
        return heap.empty();
    }
};

int main() {
    CustomMinHeap minHeap;
    minHeap.push(30);
    minHeap.push(10);
    minHeap.push(20);
    
    cout << "Top element: " << minHeap.top() << endl; // Output: 10
    
    minHeap.pop();
    cout << "Top after pop: " << minHeap.top() << endl; // Output: 20
    
    minHeap.push(5);
    cout << "Top after pushing 5: " << minHeap.top() << endl; // Output: 5
    
    return 0;
}





















/*
 * Topic: Complete Custom Heap Class (Insert, Extract, Heapify)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমরা একটি পূর্ণাঙ্গ Custom Min-Heap ক্লাস তৈরি করব যেখানে হিপের মূল অপারেশনগুলো থাকবে:
 * ১. `push(val)`: নতুন মান হিপের শেষে যুক্ত করা এবং `heapifyUp` কল করে উপরে ওঠানো। (O(log N))
 * ২. `pop()`: রুটের মান (সবচেয়ে ছোট) বের করে নেওয়া। শেষের এলিমেন্টকে রুটে এনে `heapifyDown` কল করে নিচে নামানো। (O(log N))
 * ৩. `top()`: রুটের মান রিটার্ন করা। (O(1))
 * 
 * এটি ইন্টারভিউতে "Implement a Priority Queue / Heap from scratch" প্রশ্ন এলে কাজে লাগবে।
 */