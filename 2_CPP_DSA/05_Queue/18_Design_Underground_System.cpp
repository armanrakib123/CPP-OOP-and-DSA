#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;


class UndergroundSystem {
private:
    // id -> {startStation, startTime}
    unordered_map<int, pair<string, int>> checkInMap;
    // route -> {totalTime, totalTrips}
    unordered_map<string, pair<long long, int>> journeyMap;

public:
    UndergroundSystem() {
        // Constructor
    }
    
    void checkIn(int id, string stationName, int t) {
        checkInMap[id] = {stationName, t};
    }
    
    void checkOut(int id, string stationName, int t) {
        // চেক-ইন ডেটা বের করা
        auto checkInData = checkInMap[id];
        string startStation = checkInData.first;
        int startTime = checkInData.second;
        
        // রুট তৈরি এবং সময় হিসাব
        string route = startStation + "-" + stationName;
        int travelTime = t - startTime;
        
        // জার্নি ম্যাপ আপডেট করা
        journeyMap[route].first += travelTime; // total time
        journeyMap[route].second += 1;         // total trips
        
        // মেমরি ক্লিনআপ
        checkInMap.erase(id);
    }
    
    double getAverageTime(string startStation, string endStation) {
        string route = startStation + "-" + endStation;
        auto journeyData = journeyMap[route];
        
        long long totalTime = journeyData.first;
        int totalTrips = journeyData.second;
        
        return (double)totalTime / totalTrips;
    }
};

int main() {
    UndergroundSystem* us = new UndergroundSystem();
    us->checkIn(45, "Leyton", 3);
    us->checkIn(32, "Paradise", 8);
    us->checkOut(45, "Waterloo", 15); // Leyton to Waterloo: 15-3 = 12
    us->checkOut(32, "Cambridge", 22);
    
    cout << "Avg Leyton->Waterloo: " << us->getAverageTime("Leyton", "Waterloo") << endl; // Output: 12.0
    
    us->checkIn(10, "Leyton", 24);
    us->checkOut(10, "Waterloo", 38); // Leyton to Waterloo: 38-24 = 14
    
    cout << "Avg Leyton->Waterloo: " << us->getAverageTime("Leyton", "Waterloo") << endl; // Output: 13.0 ( (12+14)/2 )
    
    delete us;
    return 0;
}























/*
 * Problem: 1396. Design Underground System (LeetCode Medium)
 * 
 * Approach & Intuition (লজিক ও ধারণা):
 * একটি ট্রেন স্টেশনের সিস্টেম ডিজাইন করতে হবে যেখানে:
 * - checkIn: একজন কাস্টমার কোনো স্টেশনে চেক-ইন করে।
 * - checkOut: কাস্টমার কোনো স্টেশনে চেক-আউট করে।
 * - getAverageTime: দুটি স্টেশনের (Start থেকে End) ভ্রমণের গড় (average) সময় বের করতে হবে।
 * 
 * Optimal Approach (Two Hash Maps):
 * ১. `checkInMap`: এটি ট্র্যাক করবে কে (id), কোথা থেকে (stationName), কখন (t) চেক-ইন করেছে। 
 *    (id -> {stationName, time})
 * ২. `journeyMap`: এটি দুটি স্টেশনের রুটের (যেমন: "Start-End") মোট সময় এবং কতজন ট্রাভেল করেছে তা সেভ রাখবে।
 *    (route -> {totalTime, totalTrips})
 * 
 * যখন কেউ চেক-আউট করবে, আমরা `checkInMap` থেকে তার শুরুর টাইম ও স্টেশন বের করব। 
 * এরপর রুট তৈরি করে `journeyMap` এ মোট সময় ও ট্রিপ সংখ্যা আপডেট করব।
 * 
 * Time Complexity: O(1) - সব ফাংশনের জন্য।
 * Space Complexity: O(P + S^2) - P হলো যাত্রীর সংখ্যা এবং S হলো স্টেশনের সংখ্যা।
 */