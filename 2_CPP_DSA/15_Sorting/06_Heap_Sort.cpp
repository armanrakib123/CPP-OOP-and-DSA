#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void heapify(vector<int>& arr, int n, int i) {
        int largest = i; 
        int left = 2 * i + 1; 
        int right = 2 * i + 2;
        
        if (left < n && arr[left] > arr[largest]) {
            largest = left;
        }
        
        if (right < n && arr[right] > arr[largest]) {
            largest = right;
        }
        
        if (largest != i) {
            swap(arr[i], arr[largest]);
            
            heapify(arr, n, largest);
        }
    }

public:
    void heapSort(vector<int>& arr) {
        int n = arr.size();
        
        for (int i = n / 2 - 1; i >= 0; i--) {
            heapify(arr, n, i);
        }
        
        for (int i = n - 1; i > 0; i--) {
            swap(arr[0], arr[i]);
            
            heapify(arr, i, 0);
        }
    }
};

int main() {
    vector<int> arr = {12, 11, 13, 5, 6, 7};
    
    Solution sol;
    sol.heapSort(arr);
    
    cout << "Heap Sorted Array: ";
    for (int num : arr) cout << num << " ";
    cout << endl;
    // Output: 5 6 7 11 12 13
    
    return 0;
}

























/*
 * Problem: Heap Sort (Sorting Algorithm)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * হিপ সর্ট হলো Binary Heap (Max Heap) ডেটা স্ট্রাকচার ব্যবহার করে সর্টিং।
 * একটি Max Heap এ সবচেয়ে বড় উপাদানটি সবসময় রুটে (প্রথম পজিশনে) থাকে।
 * আমরা সেই বড় উপাদানটিকে রুট থেকে সরিয়ে অ্যারের শেষে রাখব এবং বাকি অ্যারেকে আবার Heap বানাব (Heapify)।
 * 
 * Optimal Approach (In-place O(1) Space):
 * ১. প্রথমে পুরো অ্যারেকে একটি Max Heap এ রূপান্তর করব। 
 *    (নিচের দিকের নোডগুলো থেকে শুরু করে Heapify করে রুটে যাব)।
 * ২. এরপর রুট উপাদানটিকে (যা সবচেয়ে বড়) অ্যারের একেবারে শেষের উপাদানের সাথে সোয়াপ করব।
 * ৩. এখন অ্যারের সাইজ ১ কমিয়ে দেব (শেষ উপাদানটি সর্টেড হয়ে গেছে) এবং রুট নোডে Heapify কল করে নতুন Max Heap বানাব।
 * ৪. এই প্রক্রিয়াটি শেষ পর্যন্ত চলতে থাকবে।
 * 
 * Time Complexity: O(N log N) (সব কেসের জন্য)
 * Space Complexity: O(1) (In-place)
 */