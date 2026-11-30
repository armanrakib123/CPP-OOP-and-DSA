#include <iostream>
#include <vector>

using namespace std;

class Solution {
private:
    void merge(vector<int>& arr, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;
        
        vector<int> L(n1);
        vector<int> R(n2);
        
        for (int i = 0; i < n1; i++) L[i] = arr[left + i];
        for (int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];
        
        int i = 0, j = 0, k = left;
        
        while (i < n1 && j < n2) {
            if (L[i] <= R[j]) {
                arr[k++] = L[i++];
            } else {
                arr[k++] = R[j++];
            }
        }
        
        while (i < n1) arr[k++] = L[i++];
        while (j < n2) arr[k++] = R[j++];
    }
    
    void mergeSortHelper(vector<int>& arr, int left, int right) {
        if (left >= right) return;
        
        int mid = left + (right - left) / 2;
        
        mergeSortHelper(arr, left, mid);
        mergeSortHelper(arr, mid + 1, right);
        
        merge(arr, left, mid, right);
    }

public:
    void mergeSort(vector<int>& arr) {
        mergeSortHelper(arr, 0, arr.size() - 1);
    }
};

int main() {
    vector<int> arr = {38, 27, 43, 3, 9, 82, 10};
    
    Solution sol;
    sol.mergeSort(arr);
    
    cout << "Merge Sorted Array: ";
    for (int num : arr) cout << num << " ";
    cout << endl;
    // Output: 3 9 10 27 38 43 82
    
    return 0;
}






















/*
 * Problem: Merge Sort (Sorting Algorithm) - **FAANG Divide and Conquer**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * মার্জ সর্ট একটি Divide and Conquer (ভাগ করো ও জয় করো) অ্যালগরিদম।
 * এটি অ্যারেকে দুই ভাগে ভাগ করতে থাকে যতক্ষণ না প্রতিটি ভাগে মাত্র ১টি উপাদান থাকে। 
 * এরপর সেই ছোট ছোট সর্টেড ভাগগুলোকে জোড়া (merge) লাগিয়ে একটি বড় সর্টেড অ্যারে তৈরি করে।
 * 
 * Optimal Approach:
 * ১. `mergeSort(arr, left, right)`: 
 *    - `mid` বের করে বাম অংশ `mergeSort(left, mid)` এবং ডান অংশ `mergeSort(mid+1, right)` এ ভাগ করব।
 * ২. `merge(arr, left, mid, right)`:
 *    - দুটি সর্টেড অংশকে মার্জ করার জন্য একটি টেম্পোরারি (temporary) অ্যারে ব্যবহার করব।
 *    - দুটি পয়েন্টার দিয়ে দুটি অংশ থেকে ছোট উপাদানটি টেম্পোরারি অ্যারেতে নেব।
 *    - শেষে টেম্পোরারি অ্যারের মানগুলো মূল অ্যারেতে কপি করে দেব।
 * 
 * Time Complexity: O(N log N) (সব কেসের জন্যই)
 * Space Complexity: O(N) (টেম্পোরারি অ্যারের জন্য)
 */