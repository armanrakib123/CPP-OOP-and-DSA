#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    void bubbleSort(vector<int>& arr) {
        int n = arr.size();
        bool swapped;
        
        for (int i = 0; i < n - 1; i++) {
            swapped = false;
            for (int j = 0; j < n - i - 1; j++) {
                if (arr[j] > arr[j + 1]) {
                    swap(arr[j], arr[j + 1]);
                    swapped = true;
                }
            }
            if (!swapped) {
                break;
            }
        }
    }
};

int main() {
    vector<int> arr = {64, 34, 25, 12, 22, 11, 90};
    
    Solution sol;
    sol.bubbleSort(arr);
    
    cout << "Bubble Sorted Array: ";
    for (int num : arr) cout << num << " ";
    cout << endl;
    // Output: 11 12 22 25 34 64 90
    
    return 0;
}
























/*
 * Problem: Bubble Sort (Sorting Algorithm)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * বাবল সর্ট হলো সবচেয়ে সহজ সর্টিং অ্যালগরিদম। 
 * এটি বারবার পাশাপাশি দুটি উপাদান (adjacent elements) তুলনা করে এবং যদি তারা ভুল অর্ডারে থাকে (অর্থাৎ প্রথমটি দ্বিতীয়টির চেয়ে বড়), তবে তাদের সোয়াপ (swap) করে।
 * এভাবে প্রতি লুপ শেষে সবচেয়ে বড় উপাদানটি অ্যারের একেবারে শেষে গিয়ে "বাবল" এর মতো ভেসে ওঠে।
 * 
 * Optimal Approach (Optimized Bubble Sort):
 * ১. একটি `swapped` ফ্ল্যাগ ব্যবহার করব।
 * ২. যদি কোনো একটি পাসে (pass) কোনো সোয়াপ না হয়, তার মানে অ্যারেটি আগে থেকেই সর্ট হয়ে গেছে! 
 *    তখন আমরা লুপ ব্রেক করে দেব। এতে বেস্ট কেস Time Complexity O(N) হয়ে যায়।
 * 
 * Time Complexity: 
 *   - Worst & Average Case: O(N^2)
 *   - Best Case (Already Sorted): O(N)
 * Space Complexity: O(1)
 */