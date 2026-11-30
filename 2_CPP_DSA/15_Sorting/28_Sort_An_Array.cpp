#include <iostream>
#include <vector>

using namespace std;


class Solution {
private:
    void merge(vector<int>& nums, int left, int mid, int right) {
        vector<int> temp(right - left + 1);
        int i = left, j = mid + 1, k = 0;
        
        while (i <= mid && j <= right) {
            if (nums[i] <= nums[j]) {
                temp[k++] = nums[i++];
            } else {
                temp[k++] = nums[j++];
            }
        }
        
        while (i <= mid) temp[k++] = nums[i++];
        while (j <= right) temp[k++] = nums[j++];
        
        for (int p = 0; p < temp.size(); p++) {
            nums[left + p] = temp[p];
        }
    }
    
    void mergeSort(vector<int>& nums, int left, int right) {
        if (left >= right) return;
        
        int mid = left + (right - left) / 2;
        
        mergeSort(nums, left, mid);
        mergeSort(nums, mid + 1, right);
        
        merge(nums, left, mid, right);
    }

public:
    vector<int> sortArray(vector<int>& nums) {
        mergeSort(nums, 0, nums.size() - 1);
        return nums;
    }
};

int main() {
    vector<int> nums = {5, 2, 3, 1};
    
    Solution sol;
    vector<int> res = sol.sortArray(nums);
    
    cout << "Sorted Array: ";
    for (int num : res) cout << num << " ";
    cout << endl;
    // Output: 1 2 3 5
    
    return 0;
}



























/*
 * Problem: 912. Sort an Array (LeetCode Medium) - **FAANG Sorting Core**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি অ্যারে দেওয়া আছে। কোনো বিল্ট-ইন ফাংশন ছাড়া একে সর্ট করতে হবে O(N log N) সময়ে।
 * 
 * Optimal Approach (Merge Sort):
 * যদিও QuickSort সাধারণত ফাস্ট, কিন্তু এর Worst Case O(N^2)। 
 * LeetCode এর কিছু টেস্ট কেসে (যেমন: অনেক ডুপ্লিকেট বা আগে থেকেই সর্টেড অ্যারে) QuickSort টাইম আউট (TLE) খায়।
 * তাই Merge Sort হলো সবচেয়ে নিরাপদ এবং কনসিস্টেন্ট O(N log N) সলিউশন। 
 * (বিকল্প হিসেবে Heap Sort-ও ব্যবহার করা যায়)।
 * 
 * এখানে আমরা Merge Sort ইমপ্লিমেন্ট করছি। (এর লজিক আমরা আগেই বিস্তারিত দেখেছি, এটি শুধু প্র্যাকটিস)।
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */