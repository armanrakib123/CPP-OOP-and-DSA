#include <iostream>
#include <queue>

using namespace std;


class MovingAverage {
private:
    int sizeLimit;
    double windowSum;
    queue<int> q;

public:
    MovingAverage(int size) {
        sizeLimit = size;
        windowSum = 0.0;
    }
    
    double next(int val) {
        // যদি কিউ ফুল হয়ে যায়, তবে সবচেয়ে পুরনো ডেটা বাদ দেওয়া
        if (q.size() == sizeLimit) {
            windowSum -= q.front();
            q.pop();
        }
        
        // নতুন ডেটা যোগ করা
        q.push(val);
        windowSum += val;
        
        // বর্তমান কিউ সাইজ দিয়ে গড় বের করা
        return windowSum / q.size();
    }
};

// টেস্টিং ফাংশন
int main() {
    MovingAverage* m = new MovingAverage(3);
    
    cout << "Next(1): " << m->next(1) << endl;     // Output: 1.0 (1/1)
    cout << "Next(10): " << m->next(10) << endl;   // Output: 5.5 ((1+10)/2)
    cout << "Next(3): " << m->next(3) << endl;     // Output: 4.66667 ((1+10+3)/3)
    cout << "Next(5): " << m->next(5) << endl;     // Output: 6.0 ((10+3+5)/3)
    
    delete m;
    return 0;
}
























/*
 * Problem: 346. Moving Average from Data Stream (LeetCode Easy / Premium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ফিক্সড সাইজ উইন্ডো (ধরি size = 3) দেওয়া থাকবে। 
 * ডেটা স্ট্রিম থেকে একটি করে নতুন নাম্বার আসবে, আমাদের শেষ ৩টি নাম্বারের গড় (average) বের করতে হবে।
 * 
 * Optimal Approach (Using Queue):
 * আমরা একটি Queue ব্যবহার করব যার সর্বোচ্চ সাইজ হবে প্রদত্ত `size` এর সমান।
 * আমরা বর্তমান উইন্ডোর সব এলিমেন্টের যোগফল (`windowSum`) একটি ভ্যারিয়েবলে সেভ রাখব।
 * যখন নতুন কোনো এলিমেন্ট আসবে:
 * ১. যদি Queue ফুল হয়ে যায়, তবে সামনের (front) এলিমেন্টটি পপ করব এবং তার ভ্যালুটি `windowSum` থেকে বিয়োগ করব।
 * ২. নতুন এলিমেন্টটি Queue তে পুশ করব এবং `windowSum` এর সাথে যোগ করব।
 * ৩. এরপর `windowSum / Queue_Size` রিটার্ন করব।
 * 
 * Time Complexity: O(1) - প্রতিটি ডেটা আসার পর গড় বের করতে।
 * Space Complexity: O(N) - যেখানে N হলো উইন্ডোর সাইজ।
 */