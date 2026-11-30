#include <iostream>
#include <vector>
#include <numeric>
#include <cstdlib>

using namespace std;

class Solution {
private:
    vector<int> prefix_sum;
    int total_sum;

public:
    Solution(vector<int>& w) {
        int current_sum = 0;
        for (int weight : w) {
            current_sum += weight;
            prefix_sum.push_back(current_sum);
        }
        total_sum = current_sum;
    }
    
    int pickIndex() {
        int target = (rand() % total_sum) + 1;
        
        int left = 0;
        int right = prefix_sum.size() - 1;
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            if (prefix_sum[mid] < target) {
                left = mid + 1; 
            } else {
                right = mid; 
            }
        }
        
        return left;
    }
};

int main() {
    vector<int> w = {1, 3};
    Solution* obj = new Solution(w);
    
    int count_0 = 0, count_1 = 0;
    for (int i = 0; i < 10000; i++) {
        if (obj->pickIndex() == 0) count_0++;
        else count_1++;
    }
    
    cout << "Out of 10000 picks:" << endl;
    cout << "Index 0 picked: " << count_0 << " times (Expected ~2500)" << endl;
    cout << "Index 1 picked: " << count_1 << " times (Expected ~7500)" << endl;
    
    delete obj;
    return 0;
}


























/*
 * Problem: 528. Random Pick with Weight (LeetCode Medium) - **FAANG Weighted Probability**
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি `w` অ্যারে দেওয়া আছে যেখানে প্রতিটি উপাদান তার ইনডেক্সের ওজন (weight) বা সম্ভাবনা (probability) নির্দেশ করে।
 * আপনাকে এমন একটি `pickIndex()` ফাংশন বানাতে হবে যা ইনডেক্সগুলোকে তাদের ওজনের অনুপাতে (randomly) সিলেক্ট করবে।
 * উদাহরণ: `w = [1, 3]`। ইনডেক্স 0 সিলেক্ট হওয়ার সম্ভাবনা 1/4 (25%) এবং ইনডেক্স 1 সিলেক্ট হওয়ার সম্ভাবনা 3/4 (75%)।
 * 
 * Optimal Approach (Prefix Sum + Binary Search):
 * ১. প্রথমে আমরা একটি Prefix Sum অ্যারে বানাব।
 *    `w = [1, 3]` হলে `prefix_sum = [1, 4]`। 
 *    এটি একটি রেঞ্জ তৈরি করে: ইনডেক্স 0 এর জন্য [1], ইনডেক্স 1 এর জন্য [2, 3, 4]।
 * ২. মোট ওজন হলো `prefix_sum` এর শেষ উপাদান (এক্ষেত্রে 4)।
 * ৩. `pickIndex()` এ আমরা 1 থেকে মোট ওজনের মধ্যে একটি রেন্ডম সংখ্যা `target` জেনারেট করব।
 *    `target = rand() % total_sum + 1` (যেমন 1, 2, 3, 4 এর মধ্যে যেকোনো একটি)।
 * ৪. এরপর `prefix_sum` অ্যারেতে বাইনারি সার্চ (বা `lower_bound`) চালিয়ে বের করব এই `target` টি কোন ইনডেক্সের রেঞ্জে পড়েছে।
 *    - `lower_bound(target)` সেই প্রথম উপাদানটি দেবে যা `target` এর চেয়ে বড় বা সমান। 
 *    - তার ইনডেক্সটিই হবে আমাদের রেন্ডমলি সিলেক্ট করা ইনডেক্স!
 * 
 * Time Complexity: Constructor O(N), `pickIndex` O(log N)
 * Space Complexity: O(N) - Prefix Sum অ্যারের জন্য।
 */