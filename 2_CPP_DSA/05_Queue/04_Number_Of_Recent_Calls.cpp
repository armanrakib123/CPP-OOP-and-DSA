#include <iostream>
#include <queue>

using namespace std;


class RecentCounter {
private:
    queue<int> q;

public:
    RecentCounter() {
        // Constructor
    }
    
    int ping(int t) {
        // নতুন পিং অ্যাড করা
        q.push(t);
        
        // টাইম উইন্ডো [t - 3000, t] এর বাইরে থাকা পুরনো পিংগুলো বাদ দেওয়া
        while (!q.empty() && q.front() < t - 3000) {
            q.pop();
        }
        
        // বর্তমানে উইন্ডোর ভেতরে থাকা পিং এর সংখ্যা রিটার্ন করা
        return q.size();
    }
};

// টেস্টিং ফাংশন
int main() {
    RecentCounter* obj = new RecentCounter();
    cout << "Ping 1: " << obj->ping(1) << endl;       // Output: 1 [1]
    cout << "Ping 100: " << obj->ping(100) << endl;   // Output: 2 [1, 100]
    cout << "Ping 3001: " << obj->ping(3001) << endl; // Output: 3 [1, 100, 3001]
    cout << "Ping 3002: " << obj->ping(3002) << endl; // Output: 3 [100, 3001, 3002] (1 is dropped)
    
    delete obj;
    return 0;
}






















/*
 * Problem: 933. Number of Recent Calls (LeetCode Easy)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * আমাদের একটি `ping(t)` ফাংশন বানাতে হবে যা t মিলি-সেকেন্ডে কল করা হবে।
 * ফাংশনটির কাজ হলো [t - 3000, t] রেঞ্জের মধ্যে মোট কতগুলো পিং (ping) হয়েছে তা রিটার্ন করা।
 * যেহেতু পিংগুলোর টাইম (t) ক্রমানুসারে (strictly strictly increasing) আসবে, 
 * তাই আমরা খুব সহজেই একটি Queue ব্যবহার করতে পারি।
 * 
 * Optimal Approach (Using Queue):
 * আমরা প্রতিটি পিং এর টাইম Queue তে পুশ করব।
 * এরপর Queue এর সামনের (front) দিকের ডেটাগুলো চেক করব। 
 * যদি কোনো ডেটা `t - 3000` এর চেয়ে ছোট হয়, তার মানে সেটি ৩০০০ মিলি-সেকেন্ডের আগের পিং, তাই সেটি পপ (pop) করে দেব।
 * সবশেষে Queue এর বর্তমান সাইজই হলো আমাদের উত্তর।
 * 
 * Time Complexity: O(1) Amortized - যদিও একটি while লুপ আছে, কিন্তু প্রতিটি এলিমেন্ট সর্বোচ্চ একবার পুশ এবং একবার পপ হয়।
 * Space Complexity: O(W) - যেখানে W হলো উইন্ডোর সাইজ (৩০০০ মিলি-সেকেন্ডের মধ্যে সর্বোচ্চ যতগুলো পিং থাকতে পারে)।
 */