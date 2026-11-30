#include <iostream>
#include <string>

using namespace std;

// লেভেল ১: Base Class
class PaymentMethod {
protected:
    string name;

public:
    PaymentMethod(string n) : name(n) {}

    // ভার্চুয়াল মেথড (Virtual Method) - রানটাইম পলিমরফিজম নিশ্চিত করে
    virtual void pay(double amount) {
        cout << "Processing generic payment of $" << amount << " using " << name << endl;
    }

    virtual ~PaymentMethod() {} // ভার্চুয়াল ডেসট্রাক্টর মেমরি সুরক্ষার জন্য
};

// লেভেল ২: Credit Card Payment
class CreditCardPayment : public PaymentMethod {
private:
    string cardNumber;
    string cardHolder;

public:
    CreditCardPayment(string cardNum, string holder) 
        : PaymentMethod("Credit Card"), cardNumber(cardNum), cardHolder(holder) {}

    // ওভাররাইডিং মেথড
    void pay(double amount) override {
        cout << "[Credit Card] Processing transaction of $" << amount << endl;
        cout << "Charging Card: ****-****-****-" << cardNumber.substr(cardNumber.length() - 4) << endl;
        cout << "Card Holder: " << cardHolder << endl;
        cout << "[Success] Credit Card Payment Approved!" << endl;
    }
};

// লেভেল ২: PayPal Payment
class PayPalPayment : public PaymentMethod {
private:
    string email;

public:
    PayPalPayment(string paypalEmail) 
        : PaymentMethod("PayPal"), email(paypalEmail) {}

    // ওভাররাইডিং মেথড
    void pay(double amount) override {
        cout << "[PayPal] Processing transaction of $" << amount << endl;
        cout << "Logging into PayPal account: " << email << endl;
        cout << "[Success] PayPal Payment Approved!" << endl;
    }
};

// হেল্পার ফাংশন যা রানটাইম পলিমরফিজম দেখাবে
void executePayment(PaymentMethod* method, double amount) {
    method->pay(amount); // ডাইনামিক বাইন্ডিং (Dynamic Binding)
}

int main() {
    cout << "--- Payment Method Hierarchy Simulation ---" << endl;

    // ক্রেডিট কার্ড পেমেন্ট অবজেক্ট তৈরি
    CreditCardPayment cc("1234567890123456", "John Doe");
    
    // পেপাল পেমেন্ট অবজেক্ট তৈরি
    PayPalPayment pp("johndoe@email.com");

    // রানটাইম পলিমরফিজম ব্যবহার করে পেমেন্ট সম্পাদন
    cout << "\nExecuting Credit Card Payment:" << endl;
    executePayment(&cc, 250.75);

    cout << "\nExecuting PayPal Payment:" << endl;
    executePayment(&pp, 89.99);

    return 0;
}
























/**
 * Topic: Payment Method Hierarchy (Polymorphism & Inheritance)
 * File: 17_Payment_Method_Hierarchy.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ই-কমার্স সিস্টেমে বিভিন্ন পেমেন্ট গেটওয়ে ম্যানেজ করার জন্য 'Payment Method Hierarchy' ব্যবহার করা হয়।
 * 
 * জেনারেশন লেভেল:
 *              [ PaymentMethod ] (Base / Abstract-like)
 *             /               \
 *      [ CreditCardPayment ] [ PayPalPayment ] (Hierarchical)
 * 
 * রুলস:
 * ১. `PaymentMethod` ক্লাসে একটি ভার্চুয়াল ফাংশন `pay(double amount)` থাকবে।
 * ২. `CreditCardPayment` ক্লাসে কার্ড ভ্যালিডেশন এবং কার্ডের মাধ্যমে পেমেন্ট প্রসেসিং লজিক থাকবে।
 * ৩. `PayPalPayment` ক্লাসে ইমেইল অথেন্টিকেশন এবং পেপালের মাধ্যমে পেমেন্ট প্রসেস করার লজিক থাকবে।
 */
