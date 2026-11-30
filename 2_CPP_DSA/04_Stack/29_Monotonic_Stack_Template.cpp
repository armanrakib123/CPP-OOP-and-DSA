#include <iostream>
#include <vector>
#include <stack>

using namespace std;


class MonotonicStackTemplate {
public:
    // Example: Find Next Greater Element for each element
    vector<int> nextGreaterElement(vector<int>& arr) {
        int n = arr.size();
        vector<int> nge(n, -1);
        stack<int> st; // ინডেক্স সেভ রাখবে
        
        for (int i = 0; i < n; i++) {
            // Decreasing Stack: বর্তমান ভ্যালু যদি টপের চেয়ে বড় হয়, টপ পপ করো
            while (!st.empty() && arr[i] > arr[st.top()]) {
                nge[st.top()] = arr[i];
                st.pop();
            }
            st.push(i);
        }
        return nge;
    }

    // Example: Find Next Smaller Element for each element
    vector<int> nextSmallerElement(vector<int>& arr) {
        int n = arr.size();
        vector<int> nse(n, -1);
        stack<int> st;
        
        for (int i = 0; i < n; i++) {
            // Increasing Stack: বর্তমান ভ্যালু যদি টপের চেয়ে ছোট হয়, টপ পপ করো
            while (!st.empty() && arr[i] < arr[st.top()]) {
                nse[st.top()] = arr[i];
                st.pop();
            }
            st.push(i);
        }
        return nse;
    }
};

// টেস্টিং ফাংশন
int main() {
    MonotonicStackTemplate mst;
    vector<int> arr = {2, 1, 5, 6, 2, 3};
    
    vector<int> nge = mst.nextGreaterElement(arr);
    cout << "Next Greater Elements: [ ";
    for (int x : nge) cout << x << " ";
    cout << "]" << endl;
    
    vector<int> nse = mst.nextSmallerElement(arr);
    cout << "Next Smaller Elements: [ ";
    for (int x : nse) cout << x << " ";
    cout << "]" << endl;
    
    return 0;
}




























/*
 * Topic: Monotonic Stack Template (FAANG Essential)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এটি কোনো নির্দিষ্ট লিটকোড প্রবলেম নয়, এটি হলো Monotonic Stack এর একটি মাস্টার টেমপ্লেট।
 * "Next Greater Element", "Previous Smaller Element", "Largest Rectangle in Histogram" বা "Trapping Rain Water" এর মতো কঠিন সমস্যাগুলোর মূলে আছে এই Monotonic Stack।
 * 
 * Monotonic মানে হলো যা একমুখী। হয় এটি শুধুই বাড়বে (Increasing) অথবা শুধুই কমবে (Decreasing)।
 * 
 * ১. Monotonic Decreasing Stack (Next Greater Element এর জন্য):
 *    - স্ট্যাকের ওপর থেকে নিচ পর্যন্ত ভ্যালুগুলো বড় হতে থাকে।
 *    - নতুন কোনো বড় ভ্যালু আসলে, ছোট ভ্যালুগুলোকে পপ করে দেওয়া হয়।
 * 
 * ২. Monotonic Increasing Stack (Next Smaller Element এর জন্য):
 *    - স্ট্যাকের ওপর থেকে নিচ পর্যন্ত ভ্যালুগুলো ছোট হতে থাকে।
 *    - নতুন কোনো ছোট ভ্যালু আসলে, বড় ভ্যালুগুলোকে পপ করে দেওয়া হয়।
 */