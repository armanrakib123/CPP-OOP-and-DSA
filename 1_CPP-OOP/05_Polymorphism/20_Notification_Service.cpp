#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ১. Base Class (Abstract)
class Notification {
public:
    virtual void send(string recipient, string msg) = 0;
    virtual ~Notification() {}
};

// ২. Concrete Email Notification
class EmailNotification : public Notification {
public:
    void send(string recipient, string msg) override {
        cout << "[Email Service] Sending mail to: " << recipient << endl;
        cout << "  - Subject: Update Notification" << endl;
        cout << "  - Body: " << msg << endl << endl;
    }
};

// ৩. Concrete SMS Notification
class SMSNotification : public Notification {
public:
    void send(string recipient, string msg) override {
        cout << "[SMS Service] Sending SMS to: " << recipient << endl;
        cout << "  - Content: " << msg << endl << endl;
    }
};

// ৪. Concrete Push Notification
class PushNotification : public Notification {
public:
    void send(string recipient, string msg) override {
        cout << "[Push Service] Triggering push alert to DeviceID: " << recipient << endl;
        cout << "  - Alert payload: " << msg << endl << endl;
    }
};

// ৫. Notification Manager (ব্রডকাস্টার)
class NotificationManager {
private:
    vector<Notification*> channels;

public:
    void registerChannel(Notification* channel) {
        channels.push_back(channel);
    }

    // সমস্ত চ্যানেলে মেসেজ ব্রডকাস্ট করা
    void broadcast(string recipient, string msg) {
        for (Notification* ch : channels) {
            ch->send(recipient, msg); // Dynamic Dispatch!
        }
    }
};

int main() {
    cout << "--- Notification Dispatcher System ---" << endl;

    EmailNotification email;
    SMSNotification sms;
    PushNotification push;

    NotificationManager manager;
    manager.registerChannel(&email);
    manager.registerChannel(&sms);
    manager.registerChannel(&push);

    // ইউজারকে সব গেটওয়েতে নোটিফাই করা হচ্ছে
    cout << "\nBroadcasting Alert to User 'Imran':" << endl;
    manager.broadcast("Imran_Device_Or_Address", "System Maintenance scheduled in 2 hours.");

    return 0;
}




























/**
 * Topic: Notification Broadcast Service (Polymorphism)
 * File: 20_Notification_Service.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * আধুনিক নোটিফিকেশন ইঞ্জিনগুলোতে ইউজারকে একাধিক উপায়ে নোটিফাই করতে হয় (ইমেল, এসএমএস, পুশ নোটিফিকেশন)। 
 * এই সিস্টেমে ওপেন-ক্লোজড প্রিন্সিপল (Open-Closed Principle) মেনে নতুন নোটিফিকেশন টাইপ অ্যাড করতে পলিমরফিজম ব্যবহৃত হয়।
 * 
 * জেনারেশন লেভেল:
 *               [ Notification ] (Abstract Base)
 *             /        |       \
 *      [ Email ]     [ SMS ]  [ Push ]
 */