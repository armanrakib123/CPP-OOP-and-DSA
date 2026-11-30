#include <iostream>
#include <string>

using namespace std;

class CreditCard {
private:
    string cardNumber;
    int cvv;
    double creditLimit;
    double currentDebt;

public:
    CreditCard(string cNum, int cCode, double limit) {
        cardNumber = cNum;
        cvv = cCode;
        creditLimit = limit;
        currentDebt = 0.0;
    }

    // --- DATA MASKING GETTER ---
    string getMaskedCardNumber() const {
        if (cardNumber.length() == 16) {
            // প্রথম ১২টি ডিজিট হাইড করে দিচ্ছি
            return "****-****-****-" + cardNumber.substr(12, 4);
        }
        return "Invalid Card Length";
    }

    double getAvailableCredit() const {
        return creditLimit - currentDebt;
    }

    double getCurrentDebt() const {
        return currentDebt;
    }

    // --- SECURE BUSINESS LOGIC ---
    void makePurchase(double amount, int inputCvv) {
        cout << "\nInitiating purchase of $" << amount << "..." << endl;
        
        // ১. CVV ভেরিফিকেশন
        if (inputCvv != cvv) {
            cout << "[Transaction Failed] Incorrect CVV!" << endl;
            return;
        }

        // ২. ক্রেডিট লিমিট ভেরিফিকেশন
        if (amount > getAvailableCredit()) {
            cout << "[Transaction Failed] Credit Limit Exceeded!" << endl;
            return;
        }

        // ৩. ট্রানজেকশন অ্যাপ্রুভ
        currentDebt += amount;
        cout << "[Transaction Approved] Successfully purchased." << endl;
        cout << "Available Credit: $" << getAvailableCredit() << endl;
    }

    void payCreditCardBill(double amount) {
        if (amount > 0) {
            currentDebt -= amount;
            // ঋণ নেগেটিভ হলে জিরো করে দেওয়া (ক্যাশব্যাক বা ওভারপেমেন্ট হিসেবে রাখা যেতে পারে, তবে এখানে সিম্পল রাখছি)
            if (currentDebt < 0) currentDebt = 0.0;
            cout << "\nBill paid: $" << amount << ". Remaining Debt: $" << currentDebt << endl;
        }
    }
};

int main() {
    cout << "--- Initializing Credit Card ---" << endl;
    CreditCard myCard("1234567890123456", 789, 5000.0);

    // ১. কার্ড নাম্বার রিড করা (মাস্কড অবস্থায় আসবে)
    cout << "Card Number: " << myCard.getMaskedCardNumber() << endl;
    cout << "Initial Available Credit: $" << myCard.getAvailableCredit() << endl;

    // ২. ভুল CVV দিয়ে পারচেস করার চেষ্টা
    myCard.makePurchase(200.0, 111); // Failed

    // ৩. সঠিক CVV দিয়ে পারচেস
    myCard.makePurchase(1500.0, 789); // Approved

    // ৪. লিমিটের বাইরে পারচেস করার চেষ্টা
    myCard.makePurchase(4000.0, 789); // Failed: Available is 3500

    // ৫. বিল পেমেন্ট
    myCard.payCreditCardBill(500.0);
    cout << "Available Credit after bill pay: $" << myCard.getAvailableCredit() << endl;

    return 0;
}





























/**
 * Topic: Credit Card System Encapsulation (Data Masking)
 * File: 13_Credit_Card_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা দেখব এনক্যাপসুলেশন ব্যবহার করে কীভাবে সেনসিটিভ ডেটা মাস্ক (Mask) বা আংশিক হাইড করা যায়।
 * 
 * রুলস:
 * ১. `cardNumber` এবং `cvv` হবে সম্পূর্ণ প্রাইভেট।
 * ২. કાર્ડ નંબર দেখার জন্য সরাসরি কোনো Getter থাকবে না। এর বদলে `getMaskedCardNumber()` মেথড থাকবে 
 *    যা প্রথম ১২টি ডিজিট স্টার (*) দিয়ে ঢেকে শুধু শেষের ৪টি ডিজিট দেখাবে (যেমন: ****-****-****-1234)।
 * ৩. কোনো পারচেস (Purchase) করার সময় ইউজারের কাছ থেকে CVV ইনপুট নিয়ে ভেতরের অরিজিনাল CVV এর সাথে মিলিয়ে 
 *    ট্রানজেকশন অ্যাপ্রুভ করা হবে।
 */