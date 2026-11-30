#include <iostream>
#include <unordered_map>
#include <set>

using namespace std;

class NumberContainers {
private:
    // প্রাইভেট ডেটা স্ট্রাকচার: বাইরের কেউ সরাসরি এগুলো অ্যাক্সেস করতে পারবে না
    unordered_map<int, int> indexToNum;
    unordered_map<int, set<int>> numToIndices;

public:
    NumberContainers() {
        // কনস্ট্রাক্টর
    }

    // ইনডেক্সে ভ্যালু ইনসার্ট বা আপডেট করার মেথড
    void change(int index, int number) {
        // ১. যদি এই ইনডেক্সে আগে থেকেই কোনো নাম্বার থাকে, তবে সেটি মুছতে হবে
        if (indexToNum.find(index) != indexToNum.end()) {
            int oldNum = indexToNum[index];
            numToIndices[oldNum].erase(index); // পুরনো নাম্বারের সেট থেকে এই ইনডেক্সটি ডিলিট
        }
        
        // ২. নতুন নাম্বারটি ইনডেক্সে বসানো
        indexToNum[index] = number;
        numToIndices[number].insert(index); // নতুন নাম্বারের সেটে ইনডেক্সটি যোগ করা
    }

    // নির্দিষ্ট নাম্বারের সবচেয়ে ছোট ইনডেক্স খোঁজার মেথড
    int find(int number) {
        // যদি নাম্বারটি ম্যাপে থাকে এবং তার সেট খালি না হয়
        if (numToIndices.find(number) != numToIndices.end() && !numToIndices[number].empty()) {
            // সেটের প্রথম উপাদানটিই সবচেয়ে ছোট (যেহেতু set সর্টেড থাকে)
            return *numToIndices[number].begin();
        }
        return -1; // না পাওয়া গেলে -১
    }
};

int main() {
    NumberContainers nc;

    // ১. সিস্টেমে কিছু নাম্বার ইনসার্ট করা হচ্ছে
    nc.change(2, 10);
    nc.change(1, 10);
    nc.change(3, 10);
    nc.change(5, 10);

    // ২. ১০ নাম্বারটি কোন কোন ইনডেক্সে আছে তার মধ্যে সবচেয়ে ছোটটি খুঁজছি
    cout << "Find 10: " << nc.find(10) << " (Expected: 1)" << endl;

    // ৩. ইনডেক্স ১ এর ভ্যালু পরিবর্তন করে ২০ করে দিচ্ছি
    cout << "\nChanging index 1 to 20..." << endl;
    nc.change(1, 20);

    // ৪. এখন ১০ নাম্বারের সবচেয়ে ছোট ইনডেক্স খুঁজছি (ইনডেক্স ১ এখন আর ১০ নয়)
    cout << "Find 10: " << nc.find(10) << " (Expected: 2)" << endl;
    
    // ৫. ২০ নাম্বারের ইনডেক্স খুঁজছি
    cout << "Find 20: " << nc.find(20) << " (Expected: 1)" << endl;

    return 0;
}
































/**
 * Topic: System Design - LeetCode 2349 (Design a Number Container System)
 * File: 21_Design_Number_Container_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 2349 (Design a Number Container System) প্রবলেম।
 * এখানে আমরা এনক্যাপসুলেশন ব্যবহার করে ক্লাসের ভেতরে জটিল ডেটা স্ট্রাকচার লুকিয়ে রাখব।
 * 
 * রুলস:
 * ১. `change(index, number)`: নির্দিষ্ট ইনডেক্সে একটি নাম্বার রাখবে। 
 *    আগে থেকে অন্য কোনো নাম্বার থাকলে তা রিপ্লেস হয়ে যাবে।
 * ২. `find(number)`: নির্দিষ্ট নাম্বারটি যেসব ইনডেক্সে আছে, তার মধ্যে সবচেয়ে ছোট (smallest) ইনডেক্সটি রিটার্ন করবে।
 * 
 * এনক্যাপসুলেটেড ডেটা স্ট্রাকচার:
 * - `unordered_map<int, int> indexToNum`: কোন ইনডেক্সে কোন নাম্বার আছে তা ট্র্যাক করবে।
 * - `unordered_map<int, set<int>> numToIndices`: একটি নাম্বার কোন কোন ইনডেক্সে আছে তা ট্র্যাক করবে। 
 *   `std::set` ব্যবহার করার কারণ হলো এটি নিজে থেকেই ইনডেক্সগুলোকে ছোট থেকে বড় (sorted) আকারে সাজিয়ে রাখে, 
 *   যাতে `find()` অপারেশনটি দ্রুত সবচেয়ে ছোট ইনডেক্সটি রিটার্ন করতে পারে।
 */