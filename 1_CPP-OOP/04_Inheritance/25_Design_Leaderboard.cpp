#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

// ১. Base Class: Player Score Database
class ScoreRegistry {
protected:
    unordered_map<int, int> playerScores; // PlayerId -> Score

public:
    // নতুন স্কোর যোগ করা বা আপডেট করা
    void registerScore(int playerId, int score) {
        playerScores[playerId] += score;
    }

    // প্লেয়ারের স্কোর ০ করা
    void resetScore(int playerId) {
        playerScores.erase(playerId); // সিস্টেম থেকে রিমুভ করে দেওয়া
    }
};

// ২. Derived Class: Leaderboard (ScoreRegistry কে ইনহেরিট করছে)
class Leaderboard : public ScoreRegistry {
public:
    Leaderboard() : ScoreRegistry() {}

    void addScore(int playerId, int score) {
        registerScore(playerId, score); // Base Class method call
        cout << "[Leaderboard] Added " << score << " points to Player " << playerId << endl;
    }

    // শীর্ষ K সংখ্যক প্লেয়ারের টোটাল স্কোর যোগফল বের করা (O(N log K) using Min-Heap)
    int top(int K) {
        priority_queue<int, vector<int>, greater<int>> minHeap; // ছোট থেকে বড় সর্টেড রাখার জন্য

        for (auto& entry : playerScores) {
            minHeap.push(entry.second);
            if (minHeap.size() > K) {
                minHeap.pop(); // K এর বেশি উপাদান হলে সবচেয়ে ছোট স্কোরটি বাদ দেব
            }
        }

        // হ্যাপে এখন শুধু টপ K স্কোরগুলো আছে, তাদের যোগফল বের করব
        int totalSum = 0;
        while (!minHeap.empty()) {
            totalSum += minHeap.top();
            minHeap.pop();
        }

        return totalSum;
    }

    void reset(int playerId) {
        resetScore(playerId); // Base Class method call
        cout << "[Leaderboard] Reset Player " << playerId << "'s score." << endl;
    }
};

int main() {
    Leaderboard lb;

    // ১. স্কোর যোগ করা
    lb.addScore(1, 73);
    lb.addScore(2, 56);
    lb.addScore(3, 39);
    lb.addScore(4, 51);
    lb.addScore(5, 4);

    // ২. টপ ১ এবং টপ ৩ প্লেয়ারের স্কোরের যোগফল
    cout << "\nSum of Top 1 Score: " << lb.top(1) << " (Expected: 73)" << endl;
    cout << "Sum of Top 3 Scores: " << lb.top(3) << " (Expected: 73+56+51 = 180)" << endl;

    // ৩. প্লেয়ার ১ এর স্কোর রিসেট
    lb.reset(1);

    // ৪. রিসেটের পর টপ ৩ প্লেয়ারের যোগফল
    cout << "\nSum of Top 3 Scores after reset: " << lb.top(3) << " (Expected: 56+51+39 = 146)" << endl;

    return 0;
}


























/**
 * Topic: System Design - LeetCode 1244 (Design A Leaderboard)
 * File: 25_Design_Leaderboard.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1244 প্রবলেম। গেমিং সার্ভারগুলোতে স্কোরবোর্ড বা লিডারবোর্ড তৈরির সিস্টেম ডিজাইন।
 * 
 * ইনহেরিটেন্স ডিজাইন:
 * ১. Base Class `ScoreRegistry`: মেমোরিতে প্লেয়ারের আইডি অনুযায়ী স্কোর স্টোর করে রাখা (`addScore`) 
 *    এবং স্কোর রিসেট করার বেসিক ডেটাবেস মেকানিজম প্রদান করে।
 * ২. Derived Class `Leaderboard : public ScoreRegistry`: বেস ক্লাসের রেজিস্ট্রি থেকে সমস্ত স্কোর নিয়ে 
 *    তার মধ্যে শীর্ষ `K` সংখ্যক প্লেয়ারের স্কোরের যোগফল বের করার কাস্টম বিজনেস কুয়েরি (`top(K)`) ইমপ্লিমেন্ট করে।
 */