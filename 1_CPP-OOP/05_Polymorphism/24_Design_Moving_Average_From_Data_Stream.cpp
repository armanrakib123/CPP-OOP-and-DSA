#include <iostream>
#include <queue>

using namespace std;

// ১. Base Interface
class StreamAnalytics {
public:
    virtual double next(int val) = 0;
    virtual ~StreamAnalytics() {}
};

// ২. Concrete Moving Average Class
class MovingAverage : public StreamAnalytics {
private:
    int windowSize;
    int currentSum;
    queue<int> windowQueue;

public:
    // কনস্ট্রাক্টর: উইন্ডো সাইজ সেট করা
    MovingAverage(int size) : windowSize(size), currentSum(0) {}

    // নতুন ডেটা প্রসেস করে মুভিং এভারেজ রিটার্ন করা
    double next(int val) override {
        // ১. কিউ ফুল হয়ে গেলে সবচেয়ে পুরানো ডেটা বের করে দেওয়া (Sliding Window)
        if (windowQueue.size() == windowSize) {
            currentSum -= windowQueue.front();
            windowQueue.pop();
        }

        // ২. নতুন ডেটা কিউতে পুশ করা এবং সাম আপডেট করা
        windowQueue.push(val);
        currentSum += val;

        // ৩. গড় বের করা (double এ টাইপকাস্ট করে)
        return (double)currentSum / windowQueue.size();
    }
};

int main() {
    cout << "--- Moving Average from Data Stream ---" << endl;

    // পলিমরফিক পয়েন্টার দিয়ে সিস্টেম ইন্ট্যান্সিয়েশন (উইন্ডো সাইজ ৩)
    StreamAnalytics* analytics = new MovingAverage(3);

    cout << "Incoming Data: 1 -> Average: " << analytics->next(1) << " (Expected: 1.0)" << endl;
    cout << "Incoming Data: 10 -> Average: " << analytics->next(10) << " (Expected: 5.5)" << endl;
    
    // ৩ নম্বর ভ্যালু আসলে উইন্ডো ফুল হবে (১ + ১০ + ৩ = ১৪ / ৩ = ৪.৬৬)
    cout << "Incoming Data: 3 -> Average: " << analytics->next(3) << " (Expected: 4.66667)" << endl;

    // ৪ নম্বর ভ্যালু আসলে সবচেয়ে পুরানো ভ্যালু (১) বাদ পড়বে (১০ + ৩ + ৫ = ১৮ / ৩ = ৬.০)
    cout << "Incoming Data: 5 -> Average: " << analytics->next(5) << " (Expected: 6.0)" << endl;

    delete analytics; // মেমরি ক্লিন

    return 0;
}

























/**
 * Topic: System Design - LeetCode 346 (Moving Average from Data Stream) using Polymorphism
 * File: 24_Design_Moving_Average_From_Data_Stream.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 346 প্রবলেম। একটি ডেটা স্ট্রিম থেকে আসা সংখ্যাগুলোর মধ্যে সর্বশেষ N টি 
 * সংখ্যার গড় (Moving Average) বের করতে হবে।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `StreamAnalytics`: যেকোনো স্ট্রিমিং ডেটা এনালাইসিস সিস্টেমের জন্য একটি সাধারণ ইন্টারফেস। 
 *    এতে `next(int val)` নামক একটি পিওর ভার্চুয়াল মেথড থাকবে।
 * ২. Derived Class `MovingAverage`: এই ক্লাসটি `queue` ব্যবহার করে নির্দিষ্ট সাইজের স্লাইডিং উইন্ডো 
 *    মেইনটেইন করবে। যখন উইন্ডো ফুল হয়ে যাবে, তখন কিউয়ের প্রথম ইলিমেন্টটি বাদ দিয়ে নতুনটি যোগ করবে 
 *    এবং O(1) সময়ে গড় বের করবে।
 */