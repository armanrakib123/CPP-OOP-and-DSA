#include <iostream>
#include <string>

using namespace std;

class ImmutableTransaction {
private:
    // সমস্ত ডেটা মেম্বার const এবং private
    const string transactionId;
    const double amount;
    const string timestamp;

public:
    // কনস্ট্রাক্টরের ইনিশিয়ালাইজেশন লিস্টের মাধ্যমে একবারই মান সেট করা হচ্ছে
    ImmutableTransaction(string id, double amt, string time) 
        : transactionId(id), amount(amt), timestamp(time) {
        cout << "[System] Immutable Transaction Created: " << transactionId << endl;
    }

    // --- GETTERS --- 
    // মেথডগুলোকেও const করা হয়েছে যাতে এগুলো কোনোভাবেই অবজেক্টের স্টেট পরিবর্তন করতে না পারে
    string getTransactionId() const {
        return transactionId;
    }

    double getAmount() const {
        return amount;
    }

    string getTimestamp() const {
        return timestamp;
    }

    // কোনো Setter মেথড নেই!
};

int main() {
    // ১. ট্রানজেকশন অবজেক্ট তৈরি
    ImmutableTransaction tx1("TXN-98765", 1500.75, "2023-10-01 10:30:00");

    // ২. ডেটা রিড করা সম্পূর্ণ নিরাপদ
    cout << "\nTransaction Details:" << endl;
    cout << "ID: " << tx1.getTransactionId() << endl;
    cout << "Amount: $" << tx1.getAmount() << endl;
    cout << "Time: " << tx1.getTimestamp() << endl;

    // ৩. ডেটা মডিফাই বা এডিট করার কোনো উপায় নেই!
    // tx1.amount = 2000.0; // Error! 'amount' is private and const.
    // tx1.setAmount(2000.0); // Error! Setter does not exist.

    cout << "\nThis object is completely thread-safe because its state can never change." << endl;

    return 0;
}























/**
 * Topic: Immutable Class (Thread-safe Design)
 * File: 07_Immutable_Class.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Immutable Class (অপরিবর্তনশীল ক্লাস) হলো এমন একটি ক্লাস যার অবজেক্ট তৈরি হওয়ার পর 
 * এর কোনো ডেটা বা স্টেট আর কখনো পরিবর্তন করা যায় না।
 * 
 * ইমপ্লিমেন্টেশন রুলস:
 * ১. সমস্ত ডেটা মেম্বারকে `private` এবং `const` হিসেবে ডিক্লেয়ার করতে হবে।
 * ২. ডেটা মেম্বারগুলোকে শুধুমাত্র কনস্ট্রাক্টরের 'Member Initialization List' এর মাধ্যমে একবারই ভ্যালু দিতে হবে।
 * ৩. ক্লাসে শুধুমাত্র `Getter` মেথড থাকবে, কোনো `Setter` মেথড থাকবে না।
 * 
 * সুবিধা (FAANG Interview Focus):
 * - Immutable অবজেক্টগুলো স্বয়ংক্রিয়ভাবে Thread-safe হয়। অর্থাৎ মাল্টিথ্রেডিং (Multithreading) 
 *   এনভায়রনমেন্টে একাধিক থ্রেড একই সাথে এই অবজেক্টটি রিড করতে পারে এবং কোনো ডেটা করাপ্ট বা 
 *   রেস কন্ডিশন (Race Condition) হওয়ার ভয় থাকে না।
 */