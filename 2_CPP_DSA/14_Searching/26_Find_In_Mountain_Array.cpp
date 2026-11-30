#include <iostream>

using namespace std;

class MountainArray {
private:
    int* arr;
    int size;
public:
    MountainArray(int* a, int s) : arr(a), size(s) {}
    int get(int index) { return arr[index]; }
    int length() { return size; }
};


class Solution {
private:
    int findPeak(int length, MountainArray &mountainArr) {
        int left = 0, right = length - 1;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (mountainArr.get(mid) < mountainArr.get(mid + 1)) {
                left = mid + 1; 
            } else {
                right = mid; 
            }
        }
        return left;
    }
    
    int binarySearchAsc(int target, int left, int right, MountainArray &mountainArr) {
        while (left <= right) {
            int mid = left + (right - left) / 2;
            int val = mountainArr.get(mid);
            if (val == target) return mid;
            else if (val < target) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }
    
    int binarySearchDesc(int target, int left, int right, MountainArray &mountainArr) {
        while (left <= right) {
            int mid = left + (right - left) / 2;
            int val = mountainArr.get(mid);
            if (val == target) return mid;
            else if (val > target) left = mid + 1; 
            else right = mid - 1;
        }
        return -1;
    }

public:
    int findInMountainArray(int target, MountainArray &mountainArr) {
        int length = mountainArr.length();
        
        int peak = findPeak(length, mountainArr);
        
        int index = binarySearchAsc(target, 0, peak, mountainArr);
        if (index != -1) return index;
        
        return binarySearchDesc(target, peak + 1, length - 1, mountainArr);
    }
};

int main() {
    int arr[] = {1, 2, 3, 4, 5, 3, 1};
    MountainArray mountainArr(arr, 7);
    int target = 3;
    
    Solution sol;
    cout << "Index of " << target << " is: " << sol.findInMountainArray(target, mountainArr) << endl; 
    // Output: 2 (Target 3 is at index 2 and index 5. Returns minimum index 2)
    
    return 0;
}























/*
 * Problem: 1095. Find in Mountain Array (LeetCode Hard) - **FAANG Interactive Search**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি "Mountain Array" দেওয়া আছে (প্রথমে বাড়ে, একটি Peak এ পৌঁছায়, তারপর কমে)।
 * এই অ্যারে থেকে একটি `target` খুঁজতে হবে। সরাসরি অ্যারে অ্যাক্সেস করা যাবে না, `get(index)` API ব্যবহার করতে হবে।
 * যদি টার্গেট একাধিকবার থাকে, তবে সবচেয়ে ছোট ইনডেক্সটি রিটার্ন করতে হবে।
 * 
 * Optimal Approach (Triple Binary Search):
 * ১. প্রথম বাইনারি সার্চ: Peak (চূড়া) খুঁজে বের করা।
 *    - `mid` এবং `mid + 1` এর মধ্যে তুলনা করে দেখব আমরা ঊর্ধ্বমুখী নাকি নিম্নমুখী ঢালে আছি।
 *    - Peak এর ইনডেক্স পাওয়ার পর অ্যারেটি দুটি সর্টেড অংশে ভাগ হয়ে যাবে: 
 *      একটি Ascending (0 থেকে peak), আরেকটি Descending (peak+1 থেকে end)।
 * ২. দ্বিতীয় বাইনারি সার্চ: Ascending অংশে (0 থেকে peak) টার্গেট খোঁজা। 
 *    - যদি পাওয়া যায়, তবে সেটিই সবচেয়ে ছোট ইনডেক্স। সেটি রিটার্ন করব।
 * ৩. তৃতীয় বাইনারি সার্চ: যদি প্রথম অংশে না পাওয়া যায়, তবে Descending অংশে (peak+1 থেকে end) টার্গেট খুঁজব।
 *    - মনে রাখতে হবে এটি নিম্নমুখী সর্টেড, তাই বাইনারি সার্চের লজিক একটু উল্টো হবে 
 *      (মাঝের মান টার্গেটের চেয়ে বড় হলে ডানে যেতে হবে)।
 * 
 * Time Complexity: O(log N) - ৩ বার বাইনারি সার্চ।
 * Space Complexity: O(1)
 */