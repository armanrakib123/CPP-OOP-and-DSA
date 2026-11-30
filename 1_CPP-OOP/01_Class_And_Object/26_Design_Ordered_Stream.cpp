#include <iostream>
#include <vector>
#include <string>

using namespace std;

class OrderedStream {
private:
    vector<string> stream;
    int ptr; // প্রতীক্ষিত কারেন্ট ইনডেক্স

public:
    OrderedStream(int n) {
        // ১-বেসড ইনডেক্সিং এর সুবিধার্থে n + 2 সাইজের ভেক্টর নিচ্ছি
        stream.resize(n + 2, "");
        ptr = 1; // ধারাটি ১ নম্বর ইনডেক্স থেকে শুরু হবে
    }

    vector<string> insert(int idKey, string value) {
        stream[idKey] = value;
        vector<string> result;

        // যদি সদ্য ইনসার্ট হওয়া আইডিটি আমাদের প্রতীক্ষিত ptr এর সমান হয়
        if (idKey == ptr) {
            // যতক্ষণ না পর্যন্ত আমাদের স্ট্রিম খালি বা এম্পটি স্ট্রিং পাচ্ছে
            while (!stream[ptr].empty()) {
                result.push_back(stream[ptr]);
                ptr++; // পয়েন্টার পরবর্তী আইডির দিকে এগোবে
            }
        }
        return result; // পাওয়া ডেটাগুলোর চঙ্ক (Chunk) রিটার্ন হবে
    }
};

int main() {
    OrderedStream os(5);

    // ১. (3, "ccccc") ইনসার্ট করছি। প্রতীক্ষিত ptr = 1, তাই কোনো ধারাবাহিক চঙ্ক পাওয়া যাবে না।
    cout << "Insert (3, ccccc): ";
    auto r1 = os.insert(3, "ccccc");
    cout << "Returned chunk size: " << r1.size() << " (Expected: 0)" << endl;

    // ২. (1, "aaaaa") ইনসার্ট করছি। ptr = 1 ছিল, তাই এটি মিলে যাবে এবং "aaaaa" রিটার্ন হবে। ptr হবে 2.
    cout << "Insert (1, aaaaa): ";
    auto r2 = os.insert(1, "aaaaa");
    for (const auto &s : r2) cout << s << " "; // "aaaaa"
    cout << endl;

    // ৩. (2, "bbbbb") ইনসার্ট করছি। ptr = 2 ছিল, তাই এটি মিলবে। 
    // ২ এবং ৩ ("ccccc" অলরেডি ৩-এ আছে) দুটিই প্রিন্ট হবে। ptr হবে 4.
    cout << "Insert (2, bbbbb): ";
    auto r3 = os.insert(2, "bbbbb");
    for (const auto &s : r3) cout << s << " "; // "bbbbb", "ccccc"
    cout << endl;

    // ৪. (5, "eeeee") ইনসার্ট করছি। ptr = 4, তাই খালি রিটার্ন করবে।
    cout << "Insert (5, eeeee): ";
    auto r4 = os.insert(5, "eeeee");
    cout << "Returned chunk size: " << r4.size() << " (Expected: 0)" << endl;

    // ৫. (4, "ddddd") ইনসার্ট করছি। ptr = 4 ছিল, তাই এটি মিলবে এবং ৪ ও ৫ এর ডাটা একসাথে আসবে।
    cout << "Insert (4, ddddd): ";
    auto r5 = os.insert(4, "ddddd");
    for (const auto &s : r5) cout << s << " "; // "ddddd", "eeeee"
    cout << endl;

    return 0;
}

























/**
 * Topic: Class Design - LeetCode 1656 (Design Ordered Stream)
 * File: 26_Design_Ordered_Stream.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1656 (Design Ordered Stream) প্রবলেম।
 * আমাদের এমন একটি ডেটা স্ট্রিম বা প্রবাহ ডিজাইন করতে হবে যা সিকোয়েনশিয়াল বা ক্রমানুসারে ডেটা প্রসেস করে।
 * 
 * লজিক:
 * ১. আমাদের কাছে ১ থেকে N সাইজের একটি বাকেট বা ভেক্টর থাকবে যেখানে ডেটা জমতে থাকবে।
 * ২. একটি পয়েন্টার (`ptr`) থাকবে যা নির্দেশ করবে বর্তমানে আমরা ক্রমানুসারে কত নম্বর ইনডেক্সের জন্য অপেক্ষা করছি। (শুরুতে `ptr = 1`)
 * ৩. যখন কোনো ডেটা insert করা হবে, তখন আমরা সেটিকে ভেক্টরে রাখব। 
 * ৪. যদি ইনসার্ট করা ডেটাটি আমাদের প্রতীক্ষিত `ptr` এর সমান হয়, তবে আমরা `ptr` বাড়াতে থাকব যতক্ষণ না কোনো ফাঁকা ঘর পাওয়া যায় এবং 
 *    মাঝের সমস্ত ডাটা একটি লিস্ট বা ভেক্টর আকারে রিটার্ন করব।
 */
