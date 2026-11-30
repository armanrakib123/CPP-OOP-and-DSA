#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    int partition(vector<int>& arr, int low, int high) {
        int pivot = arr[high];
        int i = low - 1;   
        
        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        
        swap(arr[i + 1], arr[high]);
        return i + 1;
    }
    
    void quickSortHelper(vector<int>& arr, int low, int high) {
        if (low < high) {
            int pi = partition(arr, low, high); 
            
            quickSortHelper(arr, low, pi - 1);
            quickSortHelper(arr, pi + 1, high);
        }
    }

public:
    void quickSort(vector<int>& arr) {
        quickSortHelper(arr, 0, arr.size() - 1);
    }
};

int main() {
    vector<int> arr = {10, 7, 8, 9, 1, 5};
    
    Solution sol;
    sol.quickSort(arr);
    
    cout << "Quick Sorted Array: ";
    for (int num : arr) cout << num << " ";
    cout << endl;
    // Output: 1 5 7 8 9 10
    
    return 0;
}



















/*
 * Problem: Quick Sort (Sorting Algorithm) - **FAANG Favorite Divide & Conquer**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * কুইক সর্টও একটি Divide and Conquer অ্যালগরিদম।
 * এটি অ্যারে থেকে একটি উপাদানকে 'Pivot' (পিভট) হিসেবে বেছে নেয়। 
 * এরপর অ্যারেকে এমনভাবে সাজায় যেন পিভটের চেয়ে ছোট সব উপাদান বামে এবং বড় সব উপাদান ডানে থাকে (Partition)।
 * এরপর পিভটের বাম ও ডান অংশে রিকার্সিভলি একই কাজ করে।
 * 
 * Optimal Approach:
 * ১. `partition(arr, low, high)`:
 *    - আমরা শেষ উপাদানটিকে (`arr[high]`) পিভট হিসেবে নেব।
 *    - একটি পয়েন্টার `i = low - 1` রাখব, যা পিভটের চেয়ে ছোট উপাদানগুলোর সীমানা নির্দেশ করবে।
 *    - `j` দিয়ে লুপ চালিয়ে যদি কোনো উপাদান পিভটের চেয়ে ছোট পাই, তবে তাকে `i + 1` পজিশনের সাথে সোয়াপ করব।
 *    - লুপ শেষে পিভটকে তার সঠিক জায়গায় (`i + 1`) বসিয়ে দেব এবং সেই ইনডেক্স রিটার্ন করব।
 * ২. `quickSort(arr, low, high)`:
 *    - পার্টিশন ইনডেক্স পাব। এরপর এর বামে এবং ডানে রিকার্সিভ কল করব।
 * 
 * Time Complexity: 
 *   - Average Case: O(N log N)
 *   - Worst Case: O(N^2) (যদি অ্যারে আগে থেকেই সর্টেড থাকে এবং শেষ উপাদান পিভট হয়। এটি Random Pivot দিয়ে সমাধান করা যায়)।
 * Space Complexity: O(log N) (Recursion Stack)
 */