#include <iostream>
#include <unordered_map>
#include <stack>

using namespace std;


class FreqStack {
private:
    unordered_map<int, int> freqMap; // value -> frequency
    unordered_map<int, stack<int>> groupMap; // frequency -> stack of values
    int maxFreq;

public:
    FreqStack() {
        maxFreq = 0;
    }
    
    void push(int val) {
        int f = freqMap[val] + 1;
        freqMap[val] = f;
        
        if (f > maxFreq) {
            maxFreq = f;
        }
        
        groupMap[f].push(val);
    }
    
    int pop() {
        // সর্বোচ্চ ফ্রিকোয়েন্সির স্ট্যাক থেকে এলিমেন্ট বের করা
        int val = groupMap[maxFreq].top();
        groupMap[maxFreq].pop();
        
        // ফ্রিকোয়েন্সি কমানো
        freqMap[val]--;
        
        // যদি সর্বোচ্চ ফ্রিকোয়েন্সির স্ট্যাক খালি হয়ে যায়, maxFreq কমাতে হবে
        if (groupMap[maxFreq].empty()) {
            maxFreq--;
        }
        
        return val;
    }
};

// টেস্টিং ফাংশন
int main() {
    FreqStack* fStack = new FreqStack();
    fStack->push(5);
    fStack->push(7);
    fStack->push(5);
    fStack->push(7);
    fStack->push(4);
    fStack->push(5);
    
    cout << "Pop 1: " << fStack->pop() << endl; // Output: 5
    cout << "Pop 2: " << fStack->pop() << endl; // Output: 7
    cout << "Pop 3: " << fStack->pop() << endl; // Output: 5
    cout << "Pop 4: " << fStack->pop() << endl; // Output: 4
    
    delete fStack;
    return 0;
}

























/*
 * Problem: 895. Maximum Frequency Stack (LeetCode Hard)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * এমন একটি স্ট্যাক বানাতে হবে যা থেকে pop() করলে সবচেয়ে বেশি ফ্রিকোয়েন্সির (সবচেয়ে বেশিবার থাকা) এলিমেন্টটি বের হবে।
 * যদি একাধিক এলিমেন্টের ফ্রিকোয়েন্সি সমান হয়, তবে যেটি স্ট্যাকের ওপরের দিকে (recently pushed) আছে, সেটি বের হবে।
 * 
 * Optimal Approach (HashMap of Stacks):
 * ১. `freqMap`: কোন এলিমেন্টের ফ্রিকোয়েন্সি কত তা সেভ রাখবে।
 * ২. `groupMap`: প্রতিটি ফ্রিকোয়েন্সির জন্য একটি করে স্ট্যাক রাখবে। (যেমন, ফ্রিকোয়েন্সি 3 যাদের, তাদের স্ট্যাক)।
 * ৩. `maxFreq`: ট্র্যাক রাখবে যে বর্তমানে সর্বোচ্চ ফ্রিকোয়েন্সি কত।
 * 
 * Push: এলিমেন্টের ফ্রিকোয়েন্সি বাড়াব। ওই ফ্রিকোয়েন্সির স্ট্যাকে এলিমেন্টটি পুশ করব। maxFreq আপডেট করব।
 * Pop: maxFreq এর স্ট্যাক থেকে টপ এলিমেন্ট বের করব। এর ফ্রিকোয়েন্সি কমাব। যদি ওই স্ট্যাকটি খালি হয়ে যায়, তবে maxFreq কমাব।
 * 
 * Time Complexity: O(1) for push and pop
 * Space Complexity: O(n)
 */