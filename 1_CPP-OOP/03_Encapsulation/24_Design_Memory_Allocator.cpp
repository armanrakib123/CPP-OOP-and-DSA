#include <iostream>
#include <vector>

using namespace std;

class Allocator {
private:
    vector<int> memory; // ইন্টারনাল মেমরি স্টোরেজ (-1 মানে ফাঁকা)

public:
    // কনস্ট্রাক্টর: n সাইজের মেমরি ইনিশিয়ালাইজ করে
    Allocator(int n) {
        memory.assign(n, -1);
        cout << "[System] Memory initialized with size: " << n << endl;
    }

    // মেমরি অ্যালোকেট করার মেথড
    int allocate(int size, int mID) {
        int countFree = 0;
        int startIndex = -1;

        // বাম দিক থেকে লিনিয়ার স্ক্যান (Linear Scan)
        for (int i = 0; i < memory.size(); i++) {
            if (memory[i] == -1) { // ব্লকটি ফাঁকা
                if (countFree == 0) startIndex = i; // প্রথম ফাঁকা ব্লকের ইনডেক্স ধরে রাখা
                countFree++;

                // যদি পর্যাপ্ত ফাঁকা জায়গা পাওয়া যায়
                if (countFree == size) {
                    // ব্লকগুলোতে mID বসিয়ে দেওয়া
                    for (int j = startIndex; j < startIndex + size; j++) {
                        memory[j] = mID;
                    }
                    cout << "Allocated " << size << " blocks for mID " << mID << " at index " << startIndex << endl;
                    return startIndex;
                }
            } else {
                // মাঝে কোনো ভরা ব্লক পেলে কাউন্টার রিসেট
                countFree = 0;
            }
        }
        
        cout << "[Error] Not enough contiguous memory for mID " << mID << " (Required: " << size << ")" << endl;
        return -1; // জায়গা না পেলে
    }

    // নির্দিষ্ট mID এর মেমরি ফ্রি করার মেথড
    int freeMemory(int mID) {
        int freedCount = 0;
        
        for (int i = 0; i < memory.size(); i++) {
            if (memory[i] == mID) {
                memory[i] = -1; // ব্লকটি ফ্রি করা হলো
                freedCount++;
            }
        }
        
        cout << "Freed " << freedCount << " blocks for mID " << mID << endl;
        return freedCount;
    }
};

int main() {
    Allocator mem(10); // ১০ সাইজের মেমরি

    // ১. অ্যালোকেশন টেস্ট
    mem.allocate(1, 1); // ইনডেক্স 0 এ 1 বসবে
    mem.allocate(1, 2); // ইনডেক্স 1 এ 2 বসবে
    mem.allocate(1, 3); // ইনডেক্স 2 এ 3 বসবে
    mem.allocate(3, 4); // ইনডেক্স 3, 4, 5 এ 4 বসবে

    // ২. মাঝে থেকে মেমরি ফ্রি করা
    cout << "\nFreeing mID 1 and 2..." << endl;
    mem.freeMemory(1); 
    mem.freeMemory(2); 
    // এখন ইনডেক্স 0 এবং 1 ফাঁকা

    // ৩. ঐ ফাঁকা জায়গায় অ্যালোকেট করার চেষ্টা
    cout << "\nTrying to allocate 3 blocks..." << endl;
    mem.allocate(3, 5); // ফেইল করবে কারণ 0,1 ফাঁকা কিন্তু 2 এ ডাটা আছে (contiguous নয়)

    // ৪. ২ ব্লকের জায়গা অ্যালোকেট করা
    cout << "Trying to allocate 2 blocks..." << endl;
    mem.allocate(2, 6); // ইনডেক্স 0, 1 এ 6 বসবে (সফল)

    return 0;
}





























/**
 * Topic: System Design - LeetCode 2502 (Design Memory Allocator)
 * File: 24_Design_Memory_Allocator.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 2502 (Design Memory Allocator) প্রবলেম।
 * এখানে আমরা একটি কাস্টম মেমরি অ্যালোকেটর (যেমন OS এর RAM ম্যানেজমেন্ট) ডিজাইন করব।
 * 
 * রুলস:
 * ১. `allocate(size, mID)`: মেমরিতে বাম দিক থেকে খুঁজে সবচেয়ে প্রথম 'size' পরিমাণের ফাঁকা (contiguous free block) 
 *    জায়গাটি বের করে সেখানে `mID` বসাবে এবং শুরুর ইনডেক্সটি রিটার্ন করবে। না পেলে -১।
 * ২. `freeMemory(mID)`: মেমরিতে যেখানে যেখানে এই `mID` আছে, সেগুলোকে মুছে ফেলবে (ফাঁকা করবে) এবং 
 *    মোট কতগুলো ব্লক ফ্রি হলো তা রিটার্ন করবে।
 * 
 * এনক্যাপসুলেশন (Data Hiding):
 * - ভেতরের মেমরি অ্যারে `vector<int> memory` সম্পূর্ণ প্রাইভেট থাকবে। 
 * - বাইরে থেকে কেউ মেমরির কোনো ব্লককে সরাসরি ওভাররাইট বা করাপ্ট করতে পারবে না। 
 *   ইউজার শুধু `allocate()` আর `freeMemory()` কল করতে পারবে।
 */