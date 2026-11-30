#include <iostream>
#include <string>

using namespace std;

// শেয়ার্ড কন্টেক্সট ক্লাস (যেমন- গেম ইঞ্জিন বা সিস্টেম এনভায়রনমেন্ট)
class GameEngineContext {
public:
    int score = 0;
    string gameMode = "Survival";
};

// গেম সাবসিস্টেম (যেমন- প্লেয়ার বা স্কোরবোর্ড) যা মেইন ইঞ্জিনের রেফারেন্স হোল্ড করে
class PlayerCharacter {
private:
    string name;
    
    // রেফারেন্স মেম্বার: এটি গেমের প্রধান কন্টেক্সটকে ট্র্যাক করবে
    GameEngineContext &engineContext;

public:
    // কনস্ট্রাক্টরের মেম্বার ইনিশিয়ালাইজেশন লিস্টে অবশ্যই রেফারেন্স বাইন্ড করতে হবে
    PlayerCharacter(string playerName, GameEngineContext &context) 
        : name(playerName), engineContext(context) {
        cout << "[Player Constructor] Player '" << name << "' spawned and linked to GameEngineContext." << endl;
    }

    // প্লেয়ার যখন কোনো এনিমি মারবে, সে তার রেফারেন্স মেম্বার দিয়ে সরাসরি মেইন ইঞ্জিনের স্কোর আপডেট করে দেবে
    void killEnemy() {
        cout << name << " killed an enemy! Adding 100 points to shared score." << endl;
        engineContext.score += 100; // সরাসরি শেয়ার্ড মেমরিতে আপডেট হচ্ছে
    }
};

int main() {
    // ১. গেম ইঞ্জিন বা মেইন কন্টেক্সট অবজেক্ট তৈরি
    GameEngineContext mainEngine;
    cout << "Initial Shared Game Score: " << mainEngine.score << endl;

    cout << "--------------------------------------------------------" << endl;

    // ২. প্লেয়ার অবজেক্ট তৈরি এবং মেইন ইঞ্জিনের অ্যাড্রেস (রেফারেন্স) ইনজেক্ট করা
    PlayerCharacter player1("Hero_Alpha", mainEngine);

    // ৩. প্লেয়ার অ্যাকশন সম্পন্ন করছে
    player1.killEnemy();

    // ৪. ভেরিফিকেশন: মেইন ইঞ্জিনের স্কোর চেঞ্জ হয়েছে কিনা পরীক্ষা
    cout << "\nShared Game Score now: " << mainEngine.score << " (Updated via player1's reference member)" << endl;

    return 0;
}



























/**
 * Topic: Reference Member Initialization
 * File: 14_Reference_Member_Initialization.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ ক্লাসের ভেতরে মেম্বার হিসেবে কোনো রেফারেন্স ভ্যারিয়েবল (`Type &name`) রাখা সম্ভব। 
 * এটি সাধারণত ডিপেন্ডেন্সি ইনজেকশন (Dependency Injection) বা শেয়ার্ড কন্টেক্সট (Shared Context) ট্র্যাক করার জন্য ব্যবহৃত হয়।
 * 
 * রেফারেন্স মেম্বারের ৩টি মৌলিক নিয়ম (Core Rules):
 * ১. রেফারেন্সকে অবশ্যই তৈরির সময়ই কোনো এক্সিস্টিং অবজেক্টের সাথে বাইন্ড (bind) করতে হয়। 
 *    তাই একে কনস্ট্রাক্টরের 'Member Initialization List' এ অবশ্যই সেট করতে হবে। বডির ভেতরে অ্যাসাইন করা অবৈধ।
 * ২. একবার বাইন্ড হয়ে গেলে একে পরবর্তীতে অন্য কোনো অবজেক্টের দিকে রি-বাইন্ড (re-bind) করা যায় না।
 * ৩. রেফারেন্স কখনো NULL হতে পারে না।
 */