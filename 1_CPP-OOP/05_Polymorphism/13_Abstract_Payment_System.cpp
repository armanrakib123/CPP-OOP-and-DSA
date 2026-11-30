#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Base Class (Payment Gateway Interface)
class PaymentProcessor {
public:
    virtual bool authorize(double amount) = 0;
    virtual void processPayment(double amount) = 0;
    virtual ~PaymentProcessor() {}
};

// ২. Concrete Stripe Processor
class StripeProcessor : public PaymentProcessor {
private:
    string stripeApiKey;

public:
    StripeProcessor(string key) : stripeApiKey(key) {}

    bool authorize(double amount) override {
        cout << "[Stripe Auth] Connecting to Stripe API with key. Authorizing $" << amount << endl;
        return true; // অথরাইজেশন সফল
    }

    void processPayment(double amount) override {
        cout << "[Stripe Charge] Captured & settled transaction of $" << amount << " via Card." << endl;
    }
};

// ৩. Concrete bKash Processor
class BkashProcessor : public PaymentProcessor {
private:
    string mobileNo;

public:
    BkashProcessor(string mob) : mobileNo(mob) {}

    bool authorize(double amount) override {
        cout << "[bKash OTP] Sent OTP validation request to " << mobileNo << " for BDT " << amount << endl;
        return true; 
    }

    void processPayment(double amount) override {
        cout << "[bKash Pay] Wallet balance debited. BDT " << amount << " received successfully." << endl;
    }
};

// পেমেন্ট এক্সিকিউটর ক্লায়েন্ট (পলিমরফিক পেমেন্ট হ্যান্ডলিং)
void checkoutCart(PaymentProcessor* processor, double amount) {
    if (processor->authorize(amount)) {
        processor->processPayment(amount);
        cout << "[Checkout Success] Invoice paid successfully." << endl;
    } else {
        cout << "[Checkout Failed] Authorization failed." << endl;
    }
}

int main() {
    cout << "--- Polymorphic Payment System ---" << endl;

    // স্ট্রাইপ দিয়ে পে করা
    cout << "\nPaying with Card via Stripe:" << endl;
    StripeProcessor stripe("sk_live_12345");
    checkoutCart(&stripe, 150.50);

    // বিকাশ দিয়ে পে করা
    cout << "\nPaying with Mobile Wallet via bKash:" << endl;
    BkashProcessor bkash("01700000000");
    checkoutCart(&bkash, 12000.00);

    return 0;
}


























/**
 * Topic: Polymorphism in Payment Systems (Domain Modeling)
 * File: 13_Abstract_Payment_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো রিয়েল-ওয়ার্ল্ড ই-কমার্স সিস্টেমে বিভিন্ন পেমেন্ট মেথড (যেমন Stripe, PayPal, bKash) ইন্টিগ্রেট 
 * করার জন্য পলিমরফিক ইন্টারফেস ডিজাইন করা অপরিহার্য।
 * 
 * আর্কিটেকচার:
 * ১. Abstract Base Class `PaymentProcessor`: পেমেন্ট অথরাইজ ও ক্যাপচার করার জন্য একটি ভার্চুয়াল গাইডলাইন 
 *    বা ইন্টারফেস সেট করে।
 * ২. `StripeProcessor` এবং `BkashProcessor`: পেমেন্ট গেটওয়ের সুনির্দিষ্ট এপিআই কল এবং সিকিউরিটি 
 *    চেক মেইনটেইন করে মেথডগুলো ওভাররাইড করবে।
 */