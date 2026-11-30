#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class ATM {
private:
    // প্রতিটি নোটের সংখ্যা রাখতে long long টাইপ ব্যবহার করা হয়েছে ওভারফ্লো এড়াতে
    vector<long long> banknoteCount;
    // নোটের ফেস ভ্যালু বা ডেনোমিনেশন
    const vector<int> denoms = {20, 50, 100, 200, 500};

public:
    ATM() {
        banknoteCount.assign(5, 0); // শুরুতে এটিএম খালি
    }

    // নোট জমা করা
    void deposit(vector<int> banknotesCount) {
        for (int i = 0; i < 5; i++) {
            banknoteCount[i] += banknotesCount[i];
        }
    }

    // নোট উত্তোলন (Greedy Strategy)
    vector<int> withdraw(int amount) {
        vector<int> take(5, 0); // এই ট্রানজেকশনে কোন নোট কয়টি নেওয়া হচ্ছে তার ট্র্যাকার

        // বড় নোট থেকে শুরু করব (Index 4 down to 0)
        for (int i = 4; i >= 0; i--) {
            // এই নোটটি সর্বোচ্চ কয়টি নেওয়া সম্ভব
            long long needed = amount / denoms[i];
            // এটিএম-এ যতগুলো আছে তার বেশি তো নেওয়া যাবে না
            long long takeCount = min(needed, banknoteCount[i]);
            
            take[i] = takeCount;
            amount -= takeCount * denoms[i];
        }

        // যদি সম্পূর্ণ অ্যামাউন্ট মেলাতে পারি (amount == 0)
        if (amount == 0) {
            // এটিএম এর মূল ব্যালেন্স থেকে নোটগুলো মাইনাস করছি (Commit Transaction)
            for (int i = 0; i < 5; i++) {
                banknoteCount[i] -= take[i];
            }
            return take;
        } else {
            // মেলাতে না পারলে কিছুই ডেবিট হবে না (Rollback)
            return {-1};
        }
    }

    // এটিএম এর বর্তমান নোটের অবস্থা দেখার ফাংশন (লগিংয়ের জন্য)
    void printATMState() {
        cout << "[ATM Balance] $20: " << banknoteCount[0] 
             << " | $50: " << banknoteCount[1] 
             << " | $100: " << banknoteCount[2] 
             << " | $200: " << banknoteCount[3] 
             << " | $500: " << banknoteCount[4] << endl;
    }
};

int main() {
    ATM atm;

    // ১. এটিএম-এ কিছু নোট ডিপোজিট করি
    // ২০ ডলারের ৪টি, ৫০ ডলারের ১০টি, ১০০ ডলারের ২টি, ২০০ ডলারের ১টি, ৫০০ ডলারের ২টি
    cout << "Depositing banknotes..." << endl;
    atm.deposit({4, 10, 2, 1, 2}); 
    atm.printATMState();

    // ২. $৬০০ উইথড্র করার চেষ্টা
    // গ্রিডি অ্যালগরিদম অনুযায়ী: ৫০০ ডলারের ১টি, ১০০ ডলারের ১টি নেওয়া উচিত।
    cout << "\nWithdrawing $600..." << endl;
    auto result1 = atm.withdraw(600);
    if (result1[0] == -1) {
        cout << "Withdrawal Failed!" << endl;
    } else {
        cout << "Dispensed -> $20: " << result1[0] << ", $50: " << result1[1] 
             << ", $100: " << result1[2] << ", $200: " << result1[3] 
             << ", $500: " << result1[4] << endl;
    }
    atm.printATMState();

    // ৩. $৬০০ উইথড্র করার চেষ্টা (আবার)
    // এটিএম-এ এখন ৫০০ ডলারের নোট আছে ১টি, এবং ১০০ ডলারের নোট ১টি। 
    // ৬০০ ডলার তুলতে হলে ৫০০ ডলারের ১টি ও ৫০ ডলারের ২টি নেওয়া উচিত (কারণ ১০০ ডলারের নোট শেষ)।
    cout << "\nWithdrawing $600 again..." << endl;
    auto result2 = atm.withdraw(600);
    if (result2[0] == -1) {
        cout << "Withdrawal Failed!" << endl;
    } else {
        cout << "Dispensed -> $20: " << result2[0] << ", $50: " << result2[1] 
             << ", $100: " << result2[2] << ", $200: " << result2[3] 
             << ", $500: " << result2[4] << endl;
    }
    atm.printATMState();

    // ৪. $৩০০ উইথড্র করার চেষ্টা যা মেলানো সম্ভব নয় (নোট কম্বিনেশন নেই)
    cout << "\nAttempting to withdraw $300 (should fail)..." << endl;
    auto result3 = atm.withdraw(300);
    if (result3[0] == -1) {
        cout << "Withdrawal Failed (Transaction safely rolled back)!" << endl;
    }

    return 0;
}























/**
 * Topic: Class Design - LeetCode 2241 (Design an ATM Machine)
 * File: 28_Design_ATM_Machine.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 2241 (Design an ATM Machine) প্রবলেম।
 * এখানে আমরা একটি এটিএম বুথের ব্যাকএন্ড ক্লাস ডিজাইন করব যা ২০, ৫০, ১০০, ২০০ এবং ৫০০ ডলারের নোট রিসিভ ও উইথড্র করতে পারে।
 * 
 * অ্যালগরিদম ও ডেটা স্ট্রাকচার:
 * ১. এটিএম-এ থাকা নোটগুলোর সংখ্যা স্টোর করতে আমরা একটি সাইজ ৫ এর অ্যারে/ভেক্টর ব্যবহার করব।
 * ২. ইনডেক্সিং রুলস:
 *    - Index 0: $20, Index 1: $50, Index 2: $100, Index 3: $200, Index 4: $500
 * ৩. উইথড্রয়াল লজিক (Greedy Algorithm): 
 *    - বড় নোটগুলো আগে দিতে হবে (৫০০ ডলারের নোট আগে, তারপর ২০০, ১০০, ৫০, সবশেষে ২০)।
 *    - যদি পুরো অ্যামাউন্ট নোটের কম্বিনেশন দিয়ে মেলানো সম্ভব হয়, তবে নোটগুলো মাইনাস করব এবং কোন নোট কয়টি দিয়েছি তা রিটার্ন করব।
 *    - যদি মেলানো সম্ভব না হয়, তবে কোনো নোট এটিএম থেকে কমবে না এবং `{-1}` রিটার্ন করবে (Transactional Rollback)।
 * ৪. ওভারফ্লো প্রটেকশন (Overflow Protection): নোটের সংখ্যা অনেক বেশি হতে পারে, তাই `long long` ব্যবহার করা আবশ্যক।
 */