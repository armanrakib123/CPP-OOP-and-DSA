#include <iostream>
#include <vector>

using namespace std;


class MinHeapBuilder {
private:
    void heapifyDown(vector<int>& arr, int n, int i) {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        // যদি বাম চাইল্ড ছোট হয়
        if (left < n && arr[left] < arr[smallest])
            smallest = left;

        // যদি ডান চাইল্ড ছোট হয়
        if (right < n && arr[right] < arr[smallest])
            smallest = right;

        // যদি রুট সবচেয়ে ছোট না হয়
        if (smallest != i) {
            swap(arr[i], arr[smallest]);
            heapifyDown(arr, n, smallest);
        }
    }

public:
    void buildHeap(vector<int>& arr) {
        int n = arr.size();
        for (int i = n / 2 - 1; i >= 0; i--) {
            heapifyDown(arr, n, i);
        }
    }
};

int main() {
    vector<int> arr = {10, 20, 15, 30, 40, 5, 50};
    
    MinHeapBuilder builder;
    builder.buildHeap(arr);
    
    cout << "Min-Heap Array: ";
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;
    // Output: 5 10 15 30 40 20 50
    
    return 0;
}





















/*
 * Topic: Build Min Heap
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সাধারণ অ্যারেকে Min-Heap এ রূপান্তর করার অ্যালগরিদম।
 * Min-Heap এ যেকোনো প্যারেন্ট নোডের মান তার চাইল্ড নোডগুলোর চেয়ে ছোট বা সমান হয়।
 * 
 * এটি Max-Heap বিল্ড করার মতোই হুবহু এক, শুধু `heapify` ফাংশনে আমরা বড়টির (largest) বদলে ছোটটি (smallest) খুঁজব।
 * 
 * Time Complexity: O(N)
 * Space Complexity: O(log N)
 */