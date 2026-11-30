#include <iostream>
#include <vector>

using namespace std;


class HeapSort {
private:
    void heapify(vector<int>& arr, int n, int i) {
        int largest = i;          // বর্তমান রুট
        int left = 2 * i + 1;     // বাম চাইল্ড
        int right = 2 * i + 2;    // ডান চাইল্ড

        // যদি বাম চাইল্ড বড় হয়
        if (left < n && arr[left] > arr[largest])
            largest = left;

        // যদি ডান চাইল্ড বড় হয়
        if (right < n && arr[right] > arr[largest])
            largest = right;

        // যদি রুট সবচেয়ে বড় না হয়, সোয়াপ করে রিকার্সিভলি নিচে যাব
        if (largest != i) {
            swap(arr[i], arr[largest]);
            heapify(arr, n, largest);
        }
    }

public:
    void sort(vector<int>& arr) {
        int n = arr.size();

        // 1. Build Max-Heap (bottom-up)
        // ট্রির শেষ নন-লিফ নোড থেকে শুরু করে রুট পর্যন্ত
        for (int i = n / 2 - 1; i >= 0; i--) {
            heapify(arr, n, i);
        }

        // 2. Extract elements one by one from heap
        for (int i = n - 1; i > 0; i--) {
            // রুটের (সবচেয়ে বড়) মানটি অ্যারের শেষে পাঠানো
            swap(arr[0], arr[i]);

            // বাকি অ্যারের জন্য ম্যাক্স-হিপ মেইনটেইন করা
            heapify(arr, i, 0);
        }
    }
};

int main() {
    vector<int> arr = {12, 11, 13, 5, 6, 7};
    
    HeapSort hs;
    hs.sort(arr);
    
    cout << "Sorted Array (Heap Sort): ";
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;
    // Output: 5 6 7 11 12 13
    
    return 0;
}






















/*
 * Problem: Heap Sort Implementation
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * Heap Sort একটি O(N log N) ইন-প্লেস (in-place) সর্টিং অ্যালগরিদম।
 * ছোট থেকে বড় সাজানোর (Ascending Order) জন্য আমরা একটি Max-Heap ব্যবহার করব।
 * 
 * ধাপসমূহ:
 * ১. Build Max-Heap: প্রথমে পুরো অ্যারেটিকে একটি Max-Heap এ রূপান্তর করব। 
 *    এটি নিচ থেকে উপরে (bottom-up) `heapify` কল করে করা হয়। সময় লাগে O(N)।
 * ২. Sorting: হিপ তৈরি হওয়ার পর, হিপের প্রথম উপাদানটি (সবচেয়ে বড় মান) অ্যারের একদম শেষের উপাদানের সাথে সোয়াপ করব।
 *    এর ফলে সবচেয়ে বড় মানটি তার সঠিক জায়গায় চলে যাবে।
 * ৩. এরপর হিপের সাইজ ১ কমিয়ে রুটের জন্য আবার `heapify` কল করব যাতে বাকি অংশটি আবার Max-Heap হয়ে যায়।
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(1) - ইন-প্লেস সর্টিং (রিকার্সন স্ট্যাক ছাড়া অতিরিক্ত মেমরি লাগে না)।
 */