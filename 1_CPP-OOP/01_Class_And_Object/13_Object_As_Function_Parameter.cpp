#include <iostream>
#include <string>

using namespace std;

class Player {
public:
    string name;
    int score;

    Player(string n, int s) {
        name = n;
        score = s;
    }
};

void passByValue(Player p) {
    p.score += 10; 
    cout << "[Inside passByValue] Copy score updated to: " << p.score << endl;
}

void passByReference(Player &p) {
    p.score += 20; 
    cout << "[Inside passByReference] Original score updated to: " << p.score << endl;
}

void passByConstReference(const Player &p) {
    cout << "[Inside passByConstReference] Player: " << p.name << " has Score: " << p.score << endl;
}

int main() {
    Player player1("Messi", 80);

    cout << "Initial Score of original player1: " << player1.score << endl;
    cout << "-----------------------------------------------" << endl;

    cout << "\nCalling passByValue..." << endl;
    passByValue(player1);
    cout << "After passByValue, original score: " << player1.score << " (No change, copy was modified)" << endl;

    cout << "\nCalling passByReference..." << endl;
    passByReference(player1);
    cout << "After passByReference, original score: " << player1.score << " (Changed, direct reference)" << endl;

    cout << "\nCalling passByConstReference..." << endl;
    passByConstReference(player1);

    return 0;
}



























/**
 * Topic: Passing Objects to Functions
 * File: 13_Object_As_Function_Parameter.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ কোনো ফাংশনে অবজেক্ট পাস করার সময় আমাদের মেমরি ও পারফরম্যান্স নিয়ে সচেতন থাকতে হয়। 
 * কারণ বড় বড় ক্লাসের অবজেক্ট কপি করতে প্রচুর প্রসেসিং টাইম ও মেমরি খরচ হয়।
 * 
 * অবজেক্ট পাস করার ৩টি প্রধান পদ্ধতি:
 * ১. Pass by Value (মান দ্বারা পাস): অবজেক্টের একটি সম্পূর্ণ কপি তৈরি হয়। 
 *    ফাংশনের ভেতরের পরিবর্তন মূল অবজেক্টে প্রভাব ফেলে না। কপি করার কারণে এটি ধীরগতির।
 * ২. Pass by Reference (রেফারেন্স দ্বারা পাস): কোনো কপি তৈরি হয় না, মূল অবজেক্টের সরাসরি অ্যাড্রেস চলে যায়। 
 *    ফাংশনের ভেতরের পরিবর্তন মূল অবজেক্টকে সরাসরি আপডেট করে। এটি দ্রুতগতির।
 * ৩. Pass by Const Reference (কনস্ট্যান্ট রেফারেন্স দ্বারা পাস): এটি C++ এর সবচেয়ে বড় বেস্ট প্র্যাকটিস (FAANG Standard)। 
 *    কোনো কপি তৈরি হয় না (দ্রুতগতির), আবার অবজেক্টটিকে 'const' করার কারণে ফাংশনের ভেতর থেকে কেউ ভুল করে 
 *    অবজেক্টের ডেটা পরিবর্তন করতে পারে না (নিরাপদ)।
 */