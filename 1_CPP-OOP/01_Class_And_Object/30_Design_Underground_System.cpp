#include <iostream>
#include <unordered_map>
#include <string>
#include <iomanip>

using namespace std;

class UndergroundSystem {
private:
    // কাস্টমারের একটিভ ট্রাভেল ট্র্যাক করার জন্য
    // id -> {stationName, checkInTime}
    unordered_map<int, pair<string, int>> checkInMap;

    // ট্রাভেল স্ট্যাটিসটিক্স জমানোর জন্য
    // "startStation->endStation" -> {totalTimeSum, count}
    unordered_map<string, pair<double, int>> travelStats;

public:
    UndergroundSystem() {
        // কনস্ট্রাক্টর
    }

    // চেক-ইন মেথড
    void checkIn(int id, string stationName, int t) {
        checkInMap[id] = {stationName, t};
    }

    // চেক-আউট মেথড
    void checkOut(int id, string stationName, int t) {
        // ১. চেক-ইন রেকর্ড খুঁজে বের করা
        auto checkInInfo = checkInMap[id];
        string startStation = checkInInfo.first;
        int checkInTime = checkInInfo.second;

        // ২. ট্রাভেল করতে লাগা সময়
        int travelTime = t - checkInTime;

        // ৩. স্ট্যাটিসটিক্স ম্যাপের জন্য ইউনিক কি তৈরি
        string routeKey = startStation + "->" + stationName;

        // ৪. স্ট্যাটস আপডেট
        travelStats[routeKey].first += travelTime; // মোট সময় যোগ
        travelStats[routeKey].second += 1;          // যাত্রী সংখ্যা বৃদ্ধি

        // ৫. চেক-ইন ম্যাপ থেকে কাস্টমারকে রিমুভ করা (তার ট্রাভেল শেষ)
        checkInMap.erase(id);
    }

    // গড় সময় বের করা
    double getAverageTime(string startStation, string endStation) {
        string routeKey = startStation + "->" + endStation;
        auto stats = travelStats[routeKey];
        double totalTime = stats.first;
        int totalCount = stats.second;
        
        return totalTime / totalCount;
    }
};

int main() {
    UndergroundSystem undergroundSystem;

    cout << fixed << setprecision(5);

    // ১. কাস্টমারদের চেক-ইন করানো হচ্ছে
    undergroundSystem.checkIn(45, "Leyton", 3);
    undergroundSystem.checkIn(32, "Paradise", 8);
    undergroundSystem.checkIn(27, "Leyton", 10);

    // ২. কাস্টমারদের চেক-আউট করানো হচ্ছে
    undergroundSystem.checkOut(45, "Waterloo", 15); // Leyton -> Waterloo তে সময় লাগলো ১৫ - ৩ = ১২
    undergroundSystem.checkOut(27, "Waterloo", 20); // Leyton -> Waterloo তে সময় লাগলো ২০ - ১০ = ১০

    // ৩. Leyton থেকে Waterloo এর গড় সময় দেখা (১২ + ১০) / ২ = ১১.০
    cout << "Average Time (Leyton -> Waterloo): " 
         << undergroundSystem.getAverageTime("Leyton", "Waterloo") << " (Expected: 11.00000)" << endl;

    // ৪. আরেকটি চেক-আউট
    undergroundSystem.checkOut(32, "Cambridge", 22); // Paradise -> Cambridge তে সময় লাগলো ২২ - ৮ = ১৪
    
    // ৫. Paradise থেকে Cambridge এর গড় সময় (১৪ / ১ = ১৪.০)
    cout << "Average Time (Paradise -> Cambridge): " 
         << undergroundSystem.getAverageTime("Paradise", "Cambridge") << " (Expected: 14.00000)" << endl;

    // ৬. নতুন ট্রাভেল Leyton থেকে Waterloo তে
    undergroundSystem.checkIn(10, "Leyton", 24);
    undergroundSystem.checkOut(10, "Waterloo", 38); // সময় লাগলো ১৪

    // ৭. নতুন গড় সময় Leyton থেকে Waterloo তে (১২ + ১০ + ১৪) / ৩ = ১২.০
    cout << "Average Time (Leyton -> Waterloo) New: " 
         << undergroundSystem.getAverageTime("Leyton", "Waterloo") << " (Expected: 12.00000)" << endl;

    return 0;
}
































/**
 * Topic: Class Design - LeetCode 1396 (Design Underground System)
 * File: 30_Design_Underground_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1396 (Design Underground System) প্রবলেম।
 * এখানে আমরা একটি মেট্রো রেলওয়ে বা সাবওয়ে সিস্টেমের কাস্টমার ট্রাভেল রেকর্ডার এবং এভারেজ টাইম ক্যালকুলেটর ক্লাস ডিজাইন করব।
 * 
 * মেথডস:
 * ১. `checkIn(id, stationName, t)`: id যুক্ত কাস্টমার `stationName` স্টেশনে `t` সময়ে প্রবেশ করেছে।
 * ২. `checkOut(id, stationName, t)`: id যুক্ত কাস্টমার `stationName` স্টেশন থেকে `t` সময়ে বের হয়েছে।
 * ৩. `getAverageTime(startStation, endStation)`: startStation থেকে endStation-এ যেতে কাস্টমারদের গড় কত সময় লাগে তা হিসাব করবে।
 * 
 * অপ্টিমাইজড ডেটা স্ট্রাকচার (Data Structure choices):
 * - `checkInMap`: id -> pair<stationName, checkInTime> 
 *   কাস্টমার কোন স্টেশনে কত সময়ে প্রবেশ করেছে তা ট্র্যাক রাখতে (যেহেতু তারা ট্রাভেল শেষ করার আগ পর্যন্ত ম্যাপে থাকবে)।
 * - `travelStats`: string (startStation + "->" + endStation) -> pair<totalTimeSum, count>
 *   দুটি স্টেশনের মধ্যে মোট কত সময় ট্রাভেলে লেগেছে এবং মোট কতজন ট্রাভেল করেছে তার হিসাব রাখতে। 
 *   স্ট্রিং কনক্যাটেনেশন (যেমন- "London->Paris") ব্যবহার করে আমরা সহজেই ইউনিক কি তৈরি করব যা lookup স্পিড O(1) এ নিয়ে যায়।
 */