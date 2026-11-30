#include <iostream>
#include <string>
using namespace std;

class DatabaseConfig {
public:
    string host;
    int port;
    int maxConnections;

    DatabaseConfig() {
        host = "localhost";
        port = 3306;
        maxConnections = 100;
        cout << "[Default Constructor Called] Initialized default database settings." << endl;
    }

    void display() {
        cout << "Database Host: " << host << endl;
        cout << "Database Port: " << port << endl;
        cout << "Max Connections: " << maxConnections << endl;
        cout << "------------------------------------------" << endl;
    }
};

int main() {
    cout << "Creating db1 object..." << endl;
    DatabaseConfig db1;

    db1.display();

    cout << "Modifying db1 settings manually..." << endl;
    db1.host = "192.168.1.50";
    db1.port = 5432;
    db1.display();

    return 0;
}
























// ১. User-defined Default Constructor:
// এর কাজ হলো অবজেক্টের জন্মলগ্নে ভ্যারিয়েবলগুলোতে সঠিক এবং নিরাপদ ডিফল্ট ভ্যালু সেট করা।

/**
 * Topic: Default Constructor
 * File: 01_Default_Constructor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই মডিউলে আমরা অবজেক্টের জন্ম ও মৃত্যু অর্থাৎ Constructor (কনস্ট্রাক্টর) এবং Destructor (ডেস্ট্রাক্টর) নিয়ে বিস্তারিত জানব।
 * 
 * ১. Constructor কী?
 *    কনস্ট্রাক্টর হলো একটি বিশেষ মেম্বার ফাংশন যা অবজেক্ট তৈরি হওয়ার সাথে সাথেই স্বয়ংক্রিয়ভাবে কল হয়। 
 *    এর কোনো রিটার্ন টাইপ থাকে না (এমনকি void-ও নয়)। এর নাম ক্লাসের নামের সাথে হুবহু মিল থাকে।
 * 
 * ২. Default Constructor কী?
 *    যে কনস্ট্রাক্টরের কোনো প্যারামিটার বা আর্গুমেন্ট থাকে না, তাকে Default Constructor বলে।
 *    - যদি আমরা আমাদের ক্লাসে কোনো কনস্ট্রাক্টর না লিখি, তবে C++ কম্পাইলার নিজে থেকে একটি ডিফল্ট কনস্ট্রাক্টর 
 *      তৈরি করে নেয় (Compiler-generated default constructor)। এটি অবজেক্টের মেম্বারগুলোকে গার্বেজ ভ্যালু দিয়ে রাখতে পারে।
 *    - আর আমরা যখন নিজেরা কনস্ট্রাক্টর ডিফাইন করি, তখন তাকে User-defined default constructor বলা হয়। 
 *      এখানে আমরা অবজেক্টের ভ্যারিয়েবলগুলোর ডিফল্ট ভ্যালু ইনিশিয়ালাইজ (যেমন- ০ বা empty string) করে দিতে পারি, যা FAANG Standard।
 */