#include <iostream>
#include <vector>

using namespace std;


class MaxHeapBuilder {
private:
    void heapifyDown(vector<int>& arr, int n, int i) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && arr[left] > arr[largest])
            largest = left;

        if (right < n && arr[right] > arr[largest])
            largest = right;

        if (largest != i) {
            swap(arr[i], arr[largest]);
            heapifyDown(arr, n, largest);
        }
    }

public:
    void buildHeap(vector<int>& arr) {
        int n = arr.size();
        // শেষ নন-লিফ নোড থেকে রুট পর্যন্ত
        for (int i = n / 2 - 1; i >= 0; i--) {
            heapifyDown(arr, n, i);
        }
    }
};

int main() {
    vector<int> arr = {1, 3, 5, 4, 6, 13, 10, 9, 8, 15, 17};
    
    MaxHeapBuilder builder;
    builder.buildHeap(arr);
    
    cout << "Max-Heap Array: ";
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;
    // Output: 17 15 13 9 6 5 10 4 8 3 1
    
    return 0;
}






















/*
 * Topic: Build Max Heap
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সাধারণ অ্যারেকে Max-Heap এ রূপান্তর করার অ্যালগরিদম।
 * Max-Heap এ যেকোনো প্যারেন্ট নোডের মান তার চাইল্ড নোডগুলোর চেয়ে বড় বা সমান হয়।
 * 
 * ১. একটি সম্পূর্ণ বাইনারি ট্রিতে (অ্যারে রিপ্রেজেন্টেশন), লিফ নোডগুলো (leaf nodes) সবসময়ই নিজে নিজে একটি হিপ।
 * ২. লিফ নোডগুলো শুরু হয় `n/2` ইনডেক্স থেকে। তাই `(n/2 - 1)` হলো শেষ নন-লিফ নোড (parent node)।
 * ৩. আমরা `(n/2 - 1)` থেকে শুরু করে পিছনের দিকে `0` (রুট) পর্যন্ত লুপ চালাব এবং প্রতিটিতে `heapify` কল করব।
 * 
 * Time Complexity: O(N) - এটি প্রমাণ করা যায় যে নিচ থেকে উপরে heapify করলে মোট কাজ O(N) হয়, O(N log N) নয়।
 * Space Complexity: O(log N) - Heapify রিকার্সন স্ট্যাক।
 */