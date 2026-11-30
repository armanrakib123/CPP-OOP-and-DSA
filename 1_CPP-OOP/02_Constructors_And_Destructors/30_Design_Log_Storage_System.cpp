#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

class LogSystem {
private:
    // লগ ডাটা স্টোর করতে {ID, Timestamp} পেয়ারের ভেক্টর
    vector<pair<int, string>> logData;

    // granularity -> string length ম্যাপিং
    unordered_map<string, int> granularityLength = {
        {"Year", 4},
        {"Month", 7},
        {"Day", 10},
        {"Hour", 13},
        {"Minute", 16},
        {"Second", 19}
    };

public:
    LogSystem() {
        // কনস্ট্রাক্টর
    }

    // লগ যুক্ত করা
    void put(int id, string timestamp) {
        logData.push_back({id, timestamp});
    }

    // নির্দিষ্ট রেঞ্জ ও গ্র্যানুলারিটি অনুযায়ী লগ খোঁজা
    vector<int> retrieve(string start, string end, string granularity) {
        vector<int> result;
        int len = granularityLength[granularity];

        // সার্চ রেঞ্জ ক্রপ (Crop) করা
        string startCrop = start.substr(0, len);
        string endCrop = end.substr(0, len);

        for (const auto &log : logData) {
            string logCrop = log.second.substr(0, len);
            // স্ট্রিং কম্পারিজন (lexicographical comparison)
            if (logCrop >= startCrop && logCrop <= endCrop) {
                result.push_back(log.first);
            }
        }
        return result;
    }
};

int main() {
    LogSystem logSystem;

    // ১. সিস্টেমে কিছু লগ পুট করা হচ্ছে
    logSystem.put(1, "2017:01:01:23:59:59");
    logSystem.put(2, "2017:01:02:23:59:59");
    logSystem.put(3, "2016:01:01:00:00:00");

    // ২. রেঞ্জ কুয়েরি ১: granularity "Year"
    // ২০১৬ থেকে ২০১৭ এর মধ্যকার সব লগ (Expected: 1, 2, 3)
    cout << "Retrieve (2016->2017, Year): ";
    auto res1 = logSystem.retrieve("2016:01:01:01:01:01", "2017:01:01:23:00:00", "Year");
    for (int id : res1) cout << id << " ";
    cout << endl;

    // ৩. রেঞ্জ কুয়েরি ২: granularity "Day"
    // ২০১৭-০১-০১ থেকে ২০১৭-০১-০২ এর ভেতরের লগ (Expected: 1, 2)
    cout << "Retrieve (2017:01:01->2017:01:02, Day): ";
    auto res2 = logSystem.retrieve("2017:01:01:23:59:59", "2017:01:02:23:59:59", "Day");
    for (int id : res2) cout << id << " ";
    cout << endl;

    return 0;
}





























/**
 * Topic: Class Design - LeetCode 635 (Design Log Storage System)
 * File: 30_Design_Log_Storage_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 635 (Design Log Storage System) প্রবলেম।
 * এখানে আমরা একটি সিস্টেম বা সার্ভার লগ স্টোরেজ এবং কুয়েরি সিস্টেম ক্লাস ডিজাইন করব।
 * 
 * রুলস ও টাইমস্ট্যাম্প স্ট্রাকচার:
 * ১. লগের ফরম্যাট: `Year:Month:Day:Hour:Minute:Second` (যেমন- `2017:01:01:23:59:59`)।
 * ২. `put(id, timestamp)`: একটি ইউনিক আইডি এবং টাইমস্ট্যাম্প দিয়ে লগ স্টোর করে।
 * ৩. `retrieve(start, end, granularity)`: start এবং end লিমিটের ভেতরের সব লগ আইডি রিটার্ন করে। 
 *    এখানে `granularity` দ্বারা বোঝানো হয় তুলনা করার লেভেল (Year, Month, Day, Hour, Minute, Second)। 
 *    যেমন: granularity যদি "Day" হয়, তবে আমরা শুধু Year:Month:Day অংশটুকু তুলনা করব, বাকি Hour/Minute/Second অংশ উপেক্ষা করব।
 * 
 * অপ্টিমাইজড ডিজাইন (String Truncation Technique):
 * - আমরা গ্র্যানুলারিটি অনুযায়ী স্ট্রিংয়ের দৈর্ঘ্য (length) ম্যাপ করব:
 *   - "Year"   : প্রথম ৪টি ক্যারেক্টার (Index 0-3)
 *   - "Month"  : প্রথম ৭টি ক্যারেক্টার (Index 0-6)
 *   - "Day"    : প্রথম ১০টি ক্যারেক্টার (Index 0-9)
 *   - "Hour"   : প্রথম ১৩টি ক্যারেক্টার (Index 0-12)
 *   - "Minute" : প্রথম ১৬টি ক্যারেক্টার (Index 0-15)
 *   - "Second" : সম্পূর্ণ ১৯টি ক্যারেক্টার (Index 0-18)
 * - কুয়েরির সময় স্টার্ট, এন্ড এবং লগের টাইমস্ট্যাম্পগুলোকে এই লেন্থে কেটে নিয়ে স্ট্রেইট স্ট্রিং তুলনা (strcmp equivalent) করব।
 */