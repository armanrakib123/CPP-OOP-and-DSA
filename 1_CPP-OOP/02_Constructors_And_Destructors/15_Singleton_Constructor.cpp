#include <iostream>
#include <string>

using namespace std;

class ConfigurationManager {
private:
    string themeColor;
    
    // ১. প্রাইভেট কনস্ট্রাক্টর: বাইরে থেকে ইনস্ট্যান্স তৈরি বন্ধ
    ConfigurationManager() {
        themeColor = "Dark Mode"; // ডিফল্ট থিম
        cout << "[Singleton Constructor] Configuration Loaded." << endl;
    }

public:
    // ২. কপি কনস্ট্রাক্টর এবং কপি অ্যাসাইনমেন্ট অপারেটর ডিলিট করা
    ConfigurationManager(const ConfigurationManager &other) = delete;
    void operator=(const ConfigurationManager &other) = delete;

    // ৩. পাবলিক স্ট্যাটিক মেথড যা গ্লোবাল এক্সেস পয়েন্ট হিসেবে কাজ করে
    // Meyers' Singleton: C++11 থেকে লোকাল স্ট্যাটিক ভ্যারিয়েবল ইনিশিয়ালাইজেশন থ্রেড-সেফ।
    static ConfigurationManager& getInstance() {
        static ConfigurationManager instance; // শুধুমাত্র ১ম বার কল হলে তৈরি হবে
        return instance;
    }

    void setTheme(string color) {
        themeColor = color;
    }

    void displayConfig() {
        cout << "Theme Color: " << themeColor << endl;
        cout << "Object Address in Memory: " << this << endl;
        cout << "--------------------------------------------------------" << endl;
    }
};

int main() {
    // ConfigurationManager config; // কম্পাইলার এরর! কনস্ট্রাক্টর প্রাইভেট।
    
    // ১. ১ম বার ইনস্ট্যান্স অ্যাক্সেস করছি
    cout << "Accessing config1..." << endl;
    ConfigurationManager &config1 = ConfigurationManager::getInstance();
    config1.displayConfig();

    // ২. ২য় বার ইনস্ট্যান্স অ্যাক্সেস করছি
    cout << "Accessing config2..." << endl;
    ConfigurationManager &config2 = ConfigurationManager::getInstance();
    config2.displayConfig(); 
    // লক্ষ্য করুন: কনস্ট্রাক্টর দ্বিতীয়বার কল হয়নি এবং দুটির মেমরি অ্যাড্রেস হুবহু এক!

    // ৩. config1 এ থিম পরিবর্তন করছি
    cout << "Modifying Theme to 'Light Mode' via config1..." << endl;
    config1.setTheme("Light Mode");

    // ৪. config2 এর থিম ও চেক করে দেখি (পরিবর্তন হবে কারণ তারা একই অবজেক্ট)
    cout << "Checking config2 config after modify:" << endl;
    config2.displayConfig();

    // ৫. কপি করার চেষ্টা করলে কম্পাইলার বাধা দেবে:
    // ConfigurationManager clone = config1; // Error: use of deleted function

    return 0;
}































/**
 * Topic: Singleton Pattern (Private Constructor & Deleted Copiers)
 * File: 15_Singleton_Constructor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Singleton Pattern হলো সফটওয়্যার ডিজাইনের একটি ক্লাসিক প্যাটার্ন যা নিশ্চিত করে যে পুরো অ্যাপ্লিকেশনে 
 * একটি ক্লাসের শুধুমাত্র একটিই অবজেক্ট বা ইনস্ট্যান্স (Single Instance) থাকবে। 
 * উদাহরণ: Database Connection Pool, Configuration Manager, Log Manager.
 * 
 * এই সিস্টেমে কনস্ট্রাক্টরের রোল সবচেয়ে বড়:
 * ১. Private Constructor: কনস্ট্রাক্টরটিকে প্রাইভেট জোনে রাখা হয়, যাতে বাইরের কেউ সরাসরি `ClassName obj;` বা `new ClassName();` 
 *    লিখে নতুন অবজেক্ট তৈরি করতে না পারে।
 * ২. Static Instance & Access: ক্লাসের ভেতরে একটি পাবলিক স্ট্যাটিক মেথড থাকে (যেমন- `getInstance()`) যা ওই একটি মাত্র ইনস্ট্যান্সের 
 *    রেফারেন্স বা পয়েন্টার রিটার্ন করে। C++11 এ Meyers' Singleton সবচেয়ে আধুনিক ও থ্রেড-সেফ (Thread-safe) পদ্ধতি।
 * ৩. Deleted Copying (কপি বন্ধ করা): 
 *    - `Singleton(const Singleton&) = delete;` (কপি কনস্ট্রাক্টর ডিলিট)
 *    - `void operator=(const Singleton&) = delete;` (কপি অ্যাসাইনমেন্ট অপারেটর ডিলিট)
 *    যাতে কেউ ক্লোন বা কপি করতে না পারে।
 */