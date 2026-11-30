#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <cstdlib>

using namespace std;

// প্যাকেজের সাইজ রিপ্রেজেন্ট করার জন্য Enum
enum class Size { SMALL, MEDIUM, LARGE };

// ১. Abstract Interface (ক্লায়েন্ট বা কুরিয়ার বয়ের জন্য)
class ILockerSystem {
public:
    virtual string storePackage(string packageId, Size pkgSize) = 0;
    virtual string retrievePackage(string optCode) = 0;
    virtual ~ILockerSystem() {}
};

// লকার অবজেক্টের ইন্টারনাল স্ট্রাকচার
struct Locker {
    int id;
    Size size;
    bool isAvailable;
    string storedPackageId;
};

// ২. Concrete System Engine
class AmazonLockerEngine : public ILockerSystem {
private:
    vector<Locker> lockers;
    
    // OTP কোড দিয়ে কোন লকার খুলতে হবে, তার ম্যাপ: OTP -> Locker ID
    unordered_map<string, int> otpToLockerMap;

    // হিডেন লজিক: রেন্ডম ৬ ডিজিটের পিন জেনারেট করা
    string generateOTP() {
        string otp = "";
        for (int i = 0; i < 6; i++) {
            otp += to_string(rand() % 10);
        }
        return otp;
    }

    // হিডেন লজিক: প্যাকেজের সাইজ অনুযায়ী ফাঁকা লকার খোঁজা
    int findAvailableLocker(Size pkgSize) {
        for (int i = 0; i < lockers.size(); i++) {
            if (lockers[i].isAvailable && lockers[i].size >= pkgSize) {
                return i; // প্রথম উপযুক্ত লকারটি রিটার্ন করলাম
            }
        }
        return -1; // কোনো ফাঁকা লকার নেই
    }

public:
    AmazonLockerEngine() {
        srand(time(NULL));
        // ডেমো হিসেবে ৩টি লকার তৈরি করা হলো
        lockers.push_back({1, Size::SMALL, true, ""});
        lockers.push_back({2, Size::MEDIUM, true, ""});
        lockers.push_back({3, Size::LARGE, true, ""});
    }

    string storePackage(string packageId, Size pkgSize) override {
        int lockerIndex = findAvailableLocker(pkgSize);
        
        if (lockerIndex == -1) {
            cout << "[System] No available locker found for package " << packageId << endl;
            return "";
        }

        // লকার বুক করা হলো
        lockers[lockerIndex].isAvailable = false;
        lockers[lockerIndex].storedPackageId = packageId;

        // ইউজারের জন্য কোড তৈরি করা হলো
        string otp = generateOTP();
        otpToLockerMap[otp] = lockerIndex;

        cout << "[System] Package " << packageId << " stored in Locker " << lockers[lockerIndex].id 
             << ". Generated OTP: " << otp << endl;
        
        return otp;
    }

    string retrievePackage(string otpCode) override {
        if (otpToLockerMap.find(otpCode) == otpToLockerMap.end()) {
            cout << "[System] Invalid OTP Code!" << endl;
            return "";
        }

        int lockerIndex = otpToLockerMap[otpCode];
        string packageId = lockers[lockerIndex].storedPackageId;

        // লকারটি আনলক এবং খালি করা হলো
        lockers[lockerIndex].isAvailable = true;
        lockers[lockerIndex].storedPackageId = "";
        otpToLockerMap.erase(otpCode); // কোডটি মুছে ফেলা হলো

        cout << "[System] Locker " << lockers[lockerIndex].id << " opened successfully. Package " 
             << packageId << " retrieved." << endl;
        
        return packageId;
    }
};

int main() {
    cout << "--- Abstract Amazon Locker System ---" << endl;

    ILockerSystem* amazonLocker = new AmazonLockerEngine();

    // ১. কুরিয়ার বয় একটি বড় প্যাকেজ স্টোর করতে এল
    cout << "\n[Courier Phase]" << endl;
    string userOTP = amazonLocker->storePackage("PKG_999X", Size::LARGE);

    // ২. ইউজার তার ওটিপি দিয়ে প্যাকেজ নিতে এল
    cout << "\n[Customer Phase]" << endl;
    
    // ভুল ওটিপি ট্রাই
    amazonLocker->retrievePackage("000000");

    // সঠিক ওটিপি ট্রাই
    if (userOTP != "") {
        amazonLocker->retrievePackage(userOTP);
    }

    delete amazonLocker;
    return 0;
}



























/**
 * Topic: System Design - Amazon Locker System (Abstraction)
 * File: 26_Design_Amazon_Locker.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Amazon Locker হলো এমন একটি সিস্টেম যেখানে কুরিয়ার বয় প্যাকেজ রেখে যায় এবং ইউজার 
 * একটি সিক্রেট কোড (OTP) দিয়ে সেটি পরে সংগ্রহ করে। এর পেছনের লজিক (যেমন: প্যাকেজের 
 * সাইজ অনুযায়ী সঠিক লকার বেছে নেওয়া, পিন জেনারেট করা) বেশ জটিল। 
 * আমরা একটি ইন্টারফেস ব্যবহার করে এই সম্পূর্ণ প্রসেসটিকে অ্যাবস্ট্রাক্ট করব।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `ILockerSystem`: প্যাকেজ স্টোর এবং রিট্রিভ করার পাবলিক ইন্টারফেস।
 * ২. Derived Class `AmazonLockerEngine`: সাইজ ম্যাচিং, ওটিপি জেনারেশন এবং লকার 
 *    অ্যাসাইনমেন্টের সম্পূর্ণ হিডেন (Hidden) লজিক ইমপ্লিমেন্ট করবে।
 */