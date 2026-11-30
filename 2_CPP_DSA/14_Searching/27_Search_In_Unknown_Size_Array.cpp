#include <iostream>

using namespace std;

class ArrayReader {
private:
    int* arr;
    int size;
public:
    ArrayReader(int* a, int s) : arr(a), size(s) {}
    int get(int index) { 
        if (index >= size) return 2147483647; 
        return arr[index]; 
    }
};


class Solution {
public:
    int search(ArrayReader& reader, int target) {
        int left = 0;
        int right = 1;
        
        while (reader.get(right) < target) {
            left = right;
            right = right * 2; 
        }
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            int val = reader.get(mid);
            
            if (val == target) {
                return mid;
            } else if (val < target) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        
        return -1;
    }
};

int main() {
    int arr[] = {-1, 0, 3, 5, 9, 12};
    ArrayReader reader(arr, 6);
    int target = 9;
    
    Solution sol;
    cout << "Index of " << target << " is: " << sol.search(reader, target) << endl; 
    // Output: 4
    
    return 0;
}



























/*
 * Problem: 702. Search in a Sorted Array of Unknown Size (LeetCode Medium) - **FAANG Expanding Boundary**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি সর্টেড অ্যারে দেওয়া আছে কিন্তু আপনি এর সাইজ জানেন না! 
 * আপনি শুধু `reader.get(i)` কল করতে পারেন। যদি ইনডেক্সটি সাইজের বাইরে হয়, তবে এটি `INT_MAX` রিটার্ন করবে।
 * এই অ্যারে থেকে একটি `target` খুঁজতে হবে।
 * 
 * Optimal Approach (Expand & Binary Search):
 * যেহেতু আমরা সাইজ জানি না, তাই সরাসরি `right = size - 1` ধরে বাইনারি সার্চ করা যাবে না।
 * ১. প্রথমে আমাদের সার্চ বাউন্ডারি (Search Boundary) খুঁজে বের করতে হবে।
 * ২. `left = 0`, `right = 1` দিয়ে শুরু করব।
 * ৩. যতক্ষণ `reader.get(right) < target` হবে, ততক্ষণ আমরা বাউন্ডারি বাড়াতে থাকব।
 *    কীভাবে বাড়াব? `left = right` এবং `right = right * 2` (অর্থাৎ ডানদিকের বাউন্ডারি ডাবল করে দেব)।
 *    এভাবে খুব দ্রুত (logarithmic টাইমে) আমরা এমন একটি রেঞ্জ `[left, right]` পেয়ে যাব যার ভেতরে টার্গেটটি আছে।
 * ৪. এরপর এই `[left, right]` রেঞ্জের ওপর সাধারণ বাইনারি সার্চ চালাব।
 * 
 * Time Complexity: O(log T) - যেখানে T হলো টার্গেটের ইনডেক্স। বাউন্ডারি খুঁজতে O(log T) এবং বাইনারি সার্চে O(log T)।
 * Space Complexity: O(1)
 */