#include <iostream>
#include <string>

using namespace std;

class DatabaseConnection {
private:
    string connectionString;
    
    // mutable ভ্যারিয়েবল: এটি const অবজেক্টের ভেতরেও পরিবর্তনযোগ্য।
    // ধরি আমরা মোট কতবার কানেকশন স্ট্রিং রিড করা হয়েছে তা গুনতে চাই।
    mutable int readCount = 0; 

public:
    DatabaseConnection(string connStr) {
        connectionString = connStr;
    }

    // ১. সাধারণ নন-কনস্ট মেম্বার ফাংশন: কানেকশন স্ট্রিং পরিবর্তন করার জন্য
    void setConnectionString(string newConnStr) {
        connectionString = newConnStr;
    }

    // ২. কনস্ট মেম্বার ফাংশন: এটি অবজেক্টের কোনো নন-মিউটেবল ভ্যালু পরিবর্তন করবে না।
    // ফাংশন সিগনেচারের শেষে 'const' কি-ওয়ার্ড যুক্ত করা হয়েছে।
    void showConnectionString() const {
        // connectionString = "new_db"; // কম্পাইলার ভুল ধরবে! কারণ এটি const ফাংশন।
        
        // কিন্তু mutable ভ্যারিয়েবল আপডেট করা যাবে:
        readCount++;
        
        cout << "Database Connection: " << connectionString << endl;
        cout << "Read Access Count  : " << readCount << endl;
    }
};

int main() {
    // ১. সাধারণ অবজেক্ট তৈরি (Non-const Object)
    DatabaseConnection devDb("localhost:3306/dev_db");
    devDb.setConnectionString("localhost:3306/staging_db"); // সম্ভব
    devDb.showConnectionString();

    cout << "-----------------------------------------------" << endl;

    // ২. কনস্ট্যান্ট অবজেক্ট তৈরি (Const Object)
    const DatabaseConnection prodDb("production-server.com:5432/prod_db");

    // prodDb.setConnectionString("hack_db"); 
    // কম্পাইলার এরর দেবে: prodDb ইজ এ কনস্ট অবজেক্ট, তাই নন-কনস্ট মেথড কল করা যাবে না।

    // ৩. কনস্ট মেথড কল করা (সম্ভব এবং নিরাপদ)
    cout << "Calling const method on const object..." << endl;
    prodDb.showConnectionString();
    prodDb.showConnectionString(); // readCount ২ হয়ে যাবে, কারণ এটি mutable

    return 0;
}



























/**
 * Topic: Constant Object & Const Correctness (const, mutable)
 * File: 17_Constant_Object.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ 'Const Correctness' অত্যন্ত গুরুত্বপূর্ণ একটি ডিজাইন প্রিন্সিপাল। 
 * যদি আমরা কোনো অবজেক্টের ডেটা পরিবর্তন হওয়া থেকে আটকাতে চাই, তবে তাকে `const` অবজেক্ট হিসেবে ঘোষণা করি।
 * 
 * শেখার বিষয়সমূহ:
 * ১. Constant Object: একবার ডিক্লেয়ার করলে তার ভেতরের ভ্যারিয়েবলগুলোর মান আর পরিবর্তন করা যায় না।
 * ২. Const Member Functions: একটি const অবজেক্ট শুধুমাত্র সেই মেম্বার ফাংশনগুলোই কল করতে পারে যা নিজে `const` হিসেবে ঘোষিত। 
 *    যেমন: `void display() const;`
 * ৩. Mutable Keyword: বিশেষ কিছু ক্ষেত্রে যদি const অবজেক্টের কোনো ভ্যারিয়েবল পরিবর্তন করার প্রয়োজন হয় (যেমন- রেন্ডার কাউন্টার বা লগ কাউন্টার), 
 *    তবে সেই ভ্যারিয়েবলকে `mutable` কি-ওয়ার্ড দিতে হয়। mutable ভ্যারিয়েবলকে const মেথড থেকেও এডিট করা সম্ভব।
 */