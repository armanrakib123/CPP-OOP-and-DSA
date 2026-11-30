#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

// ১. Abstract Interface (অপারেটিং সিস্টেম বা ইউজারের জন্য)
class ITaskScheduler {
public:
    virtual int computeMinimumTime(vector<char> tasks, int n) = 0;
    virtual ~ITaskScheduler() {}
};

// ২. Concrete Implementation for CPU
class CPU_Task_Scheduler : public ITaskScheduler {
private:
    // হিডেন লজিক: ফ্রিকোয়েন্সি কাউন্ট করে ফর্মুলা দিয়ে অপ্টিমাল টাইম বের করা
    int optimizeScheduleTime(vector<char>& tasks, int n) {
        vector<int> freq(26, 0);
        int maxFreq = 0;

        // প্রতিটি টাস্কের ফ্রিকোয়েন্সি বের করা এবং সবচেয়ে বেশি আসা টাস্কের কাউন্ট নেওয়া
        for (char task : tasks) {
            freq[task - 'A']++;
            maxFreq = max(maxFreq, freq[task - 'A']);
        }

        // সবচেয়ে বেশি আসা টাস্কগুলোর সংখ্যা বের করা (যেমন A এবং B উভয়েই ৩ বার করে আসতে পারে)
        int maxFreqCount = 0;
        for (int f : freq) {
            if (f == maxFreq) {
                maxFreqCount++;
            }
        }

        // ফর্মুলা: (maxFreq - 1) * (n + 1) + maxFreqCount
        // এখানে (maxFreq - 1) হলো ব্লক সংখ্যা। (n + 1) হলো প্রতিটি ব্লকের সাইজ (টাস্ক + কুলডাউন)।
        // শেষে maxFreqCount যোগ করা হয় কারণ শেষের ব্লকে কোনো কুলডাউন লাগে না।
        int timeRequired = (maxFreq - 1) * (n + 1) + maxFreqCount;

        // যদি আইডল টাইম জিরো বা নেগেটিভ হয় (অর্থাৎ অন্য টাস্ক দিয়ে কুলডাউন ফিল হয়ে গেছে), 
        // তবে অরিজিনাল টাস্কের সাইজই হবে মিনিমাম টাইম।
        return max(timeRequired, (int)tasks.size());
    }

public:
    int computeMinimumTime(vector<char> tasks, int n) override {
        cout << "[Engine] Received " << tasks.size() << " tasks with cooldown period N = " << n << endl;
        cout << "[Engine] Running Greedy Frequency Optimizer..." << endl;
        
        // অ্যাবস্ট্রাক্ট মেথড কল করা
        return optimizeScheduleTime(tasks, n);
    }
};

int main() {
    cout << "--- Abstract CPU Task Scheduler System ---" << endl;

    ITaskScheduler* scheduler = new CPU_Task_Scheduler();

    // টাস্ক লিস্ট: A আছে ৩ বার, B আছে ৩ বার। কুলডাউন ২।
    // অপ্টিমাল শিডিউল: A -> B -> idle -> A -> B -> idle -> A -> B (টোটাল টাইম ৮)
    vector<char> tasks = {'A', 'A', 'A', 'B', 'B', 'B'};
    int cooldown = 2;

    int minTime = scheduler->computeMinimumTime(tasks, cooldown);
    
    cout << "\n[Result] Minimum CPU Time required: " << minTime << " (Expected: 8)" << endl;

    delete scheduler;
    return 0;
}


























/**
 * Topic: System Design - CPU Task Scheduler (LeetCode 621) using Abstraction
 * File: 29_Design_Task_Scheduler.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 621 প্রবলেম। অপারেটিং সিস্টেমে CPU বিভিন্ন টাস্ক প্রসেস করে। একই ধরনের দুটি 
 * টাস্ক প্রসেস করার মাঝে একটি নির্দিষ্ট "Cooldown (n)" পিরিয়ড থাকতে হয়, নাহলে CPU আইডল (Idle) বসে থাকে।
 * টাস্কগুলোকে এমনভাবে সাজাতে হয় যেন CPU এর আইডল টাইম সবচেয়ে কম হয়।
 * 
 * অ্যাবস্ট্রাকশন:
 * ১. Base Class `ITaskScheduler`: ইউজার শুধু এই ইন্টারফেসের `computeMinimumTime()` মেথড কল করে 
 *    টাস্কের লিস্ট এবং কুলডাউন পাঠাবে।
 * ২. Derived Class `CPU_Task_Scheduler`: ভেতরে অত্যন্ত জটিল গ্রিডি (Greedy) অ্যালগরিদম 
 *    বা ফ্রিকোয়েন্সি কাউন্টিং ব্যবহার করে অপ্টিমাল টাইম হিসাব করবে, যা ইউজারের থেকে হিডেন থাকবে।
 */