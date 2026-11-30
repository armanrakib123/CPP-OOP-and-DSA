#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Base Class
class IPaymentGateway {
protected:
    // ভেতরের জটিল স্টেপগুলো প্রটেক্টেড (ইউজার এগুলো সরাসরি কল করতে পারবে না)
    virtual bool validateAccount() = 0;
    virtual bool runFraudCheck() = 0;
    virtual void deductAmount(double amount) = 0;

public:
    // এটি হলো একমাত্র পাবলিক ইন্টারফেস, যা পুরো জটিল প্রসেসটিকে অ্যাবস্ট্রাক্ট করে রেখেছে।
    void processPayment(double amount) {
        cout << "--- Starting Payment Transaction ---" << endl;
        
        if (!validateAccount()) {
            cout << "Transaction Failed: Account Validation Error." << endl;
            return;
        }
        
        if (!runFraudCheck()) {
            cout << "Transaction Failed: Fraudulent activity detected!" << endl;
            return;
        }

        deductAmount(amount);
        cout << "Transaction Successful! Receipt Generated." << endl;
    }
    
    virtual ~IPaymentGateway() {}
};

// ২. Concrete Implementation for PayPal
class PayPalGateway : public IPaymentGateway {
protected:
    bool validateAccount() override {
        cout << "[PayPal] Validating email and OAuth token..." << endl;
        return true;
    }

    bool runFraudCheck() override {
        cout << "[PayPal] Checking IP location and risk scores..." << endl;
        return true;
    }

    void deductAmount(double amount) override {
        cout << "[PayPal] Deducting $" << amount << " from Wallet Balance." << endl;
    }
};

// ৩. Concrete Implementation for Credit Card
class CreditCardGateway : public IPaymentGateway {
protected:
    bool validateAccount() override {
        cout << "[CreditCard] Verifying 16-digit card number and CVV..." << endl;
        return true;
    }

    bool runFraudCheck() override {
        cout << "[CreditCard] Checking 3D-Secure OTP verification..." << endl;
        return true; // সিমুলেশন: ট্রানজ্যাকশন বৈধ
    }

    void deductAmount(double amount) override {
        cout << "[CreditCard] Charging $" << amount << " against credit limit." << endl;
    }
};

int main() {
    cout << "--- Abstract Payment Gateway ---" << endl;

    // ইউজার শুধু জানে যে তাকে পেমেন্ট করতে হবে। ভেতরের ফ্রড চেক বা ভ্যালিডেশন তার দেখার বিষয় নয়।
    
    IPaymentGateway* paypal = new PayPalGateway();
    cout << "\nPaying via PayPal:" << endl;
    paypal->processPayment(55.50); // Abstraction in action

    IPaymentGateway* cc = new CreditCardGateway();
    cout << "\nPaying via Credit Card:" << endl;
    cc->processPayment(120.00); // Abstraction in action

    delete paypal;
    delete cc;

    return 0;
}

























/**
 * Topic: Abstract Payment Gateway (Template Method Pattern)
 * File: 08_Abstract_Payment_Gateway.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * অ্যাবস্ট্রাকশনের মূল লক্ষ্য হলো ভেতরের জটিলতা লুকিয়ে রাখা। একটি পেমেন্ট প্রসেসিংয়ের সময় 
 * অনেকগুলো সিকিউরিটি স্টেপ (Validation, Fraud Check, Deduction) রান হয়, যা ইউজারের জানার দরকার নেই। 
 * 
 * আর্কিটেকচার (Template Method Pattern):
 * ১. Base Class `IPaymentGateway`: এখানে একটি সাধারণ মেথড `processPayment()` থাকবে, যা অন্যান্য 
 *    অ্যাবস্ট্রাক্ট (পিওর ভার্চুয়াল) সিকিউরিটি মেথডগুলোকে একটি নির্দিষ্ট সিকোয়েন্সে কল করবে। 
 * ২. চাইল্ড ক্লাসগুলো শুধু ওই নির্দিষ্ট সিকিউরিটি মেথডগুলো ওভাররাইড করবে, কিন্তু মূল প্রসেসিং 
 *    লজিকের ফ্লো প্যারেন্ট ক্লাস দ্বারা অ্যাবস্ট্রাক্ট করা থাকবে।
 */