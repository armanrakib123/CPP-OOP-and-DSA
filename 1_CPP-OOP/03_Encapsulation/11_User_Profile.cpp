#include <iostream>
#include <string>

using namespace std;

class UserProfile {
private:
    string username; // Read-Only
    string email;
    int age;
    string accountType; // "Free" or "Premium"

public:
    // কনস্ট্রাক্টর: প্রাথমিক ডেটা সেটআপ
    UserProfile(string uName, string eMail, int userAge) {
        username = uName;
        age = (userAge > 0) ? userAge : 18; // বয়সের বেসিক ভ্যালিডেশন
        accountType = "Free"; // ডিফল্টভাবে ফ্রি অ্যাকাউন্ট
        
        // ইমেইল সেটারের মাধ্যমে ভ্যালিডেশন করে সেট করছি
        if (!setEmail(eMail)) {
            email = "invalid@domain.com";
        }
    }

    // --- GETTERS ---
    string getUsername() const { return username; }
    string getEmail() const { return email; }
    int getAge() const { return age; }
    string getAccountType() const { return accountType; }

    // --- SETTERS ---
    // ইমেইলে অবশ্যই '@' থাকতে হবে, এমন লজিক
    bool setEmail(string newEmail) {
        if (newEmail.find('@') != string::npos) {
            email = newEmail;
            return true;
        } else {
            cout << "[Error] Invalid Email Format! Missing '@'." << endl;
            return false;
        }
    }

    void setAge(int newAge) {
        if (newAge > 0 && newAge < 120) {
            age = newAge;
        } else {
            cout << "[Error] Invalid Age!" << endl;
        }
    }

    // --- BUSINESS LOGIC ---
    // অ্যাকাউন্ট আপগ্রেড করার মেথড
    void upgradeToPremium() {
        if (accountType == "Free") {
            accountType = "Premium";
            cout << "[Success] Account upgraded to Premium!" << endl;
        } else {
            cout << "[Info] Account is already Premium." << endl;
        }
    }
};

int main() {
    cout << "--- Creating User Profile ---" << endl;
    UserProfile user("coder_ninja", "ninja#gmail.com", 24); // ভুল ইমেইল ফরম্যাট

    cout << "\nCurrent Details:" << endl;
    cout << "Username: " << user.getUsername() << endl;
    cout << "Email   : " << user.getEmail() << endl;
    cout << "Type    : " << user.getAccountType() << endl;

    // ১. সঠিক ইমেইল দিয়ে আপডেট করার চেষ্টা
    cout << "\nUpdating Email to 'ninja@gmail.com'..." << endl;
    user.setEmail("ninja@gmail.com");
    cout << "Updated Email: " << user.getEmail() << endl;

    // ২. প্রিমিয়ামে আপগ্রেড করা
    cout << "\nUpgrading account..." << endl;
    user.upgradeToPremium();
    cout << "New Account Type: " << user.getAccountType() << endl;

    return 0;
}


























/**
 * Topic: User Profile Encapsulation
 * File: 11_User_Profile.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি সম্পূর্ণ 'User Profile' ক্লাস ডিজাইন করব যা এনক্যাপসুলেশনের বিভিন্ন দিক কভার করে।
 * 
 * রুলস:
 * ১. ইউজারনেম হবে Read-Only (একবার সেট হলে পরিবর্তন করা যাবে না)।
 * ২. ইমেইল আপডেট করার সময় ভ্যালিডেশন চেক হবে (ইমেইলে '@' সাইন আছে কিনা)।
 * ৩. অ্যাকাউন্টের ধরন (Free/Premium) সরাসরি পরিবর্তন করা যাবে না। এর জন্য `upgradeToPremium()` নামে 
 *    আলাদা একটি বিজনেস লজিক মেথড থাকবে।
 */