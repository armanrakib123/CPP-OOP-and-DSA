#include <iostream>
#include <string>

using namespace std;

class UserAccount {
private:
    string username;
    int age;

public:
    UserAccount(string name) {
        username = name;
        age = 18; // ডিফল্ট বয়স
    }

    string getUsername() {
        return username;
    }

    int getAge() {
        return age;
    }

    // Setter for Age with Validation Logic
    void setAge(int newAge) {
        // ভ্যালিডেশন: বয়স কখনো ০ এর কম বা ১২০ এর বেশি হতে পারে না
        if (newAge < 0) {
            cout << "[Error] Age cannot be negative! Assignment rejected." << endl;
        } 
        else if (newAge > 120) {
            cout << "[Error] Age exceeds realistic limits! Assignment rejected." << endl;
        } 
        else {
            age = newAge;
            cout << "[Success] Age updated to: " << age << endl;
        }
    }
};

int main() {
    UserAccount user("Alice");
    
    cout << "Current Age: " << user.getAge() << endl;

    cout << "\n--- Attempting Valid Update ---" << endl;
    user.setAge(25); // এটি সফল হবে

    cout << "\n--- Attempting Invalid Update (Negative) ---" << endl;
    user.setAge(-5); // এটি রিজেক্ট হবে

    cout << "\n--- Attempting Invalid Update (Too High) ---" << endl;
    user.setAge(150); // এটি রিজেক্ট হবে

    cout << "\nFinal Age: " << user.getAge() << endl; // বয়স ২৫-ই থাকবে

    return 0;
}



























/**
 * Topic: Validation In Setters
 * File: 04_Validation_In_Setter.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ইন্টারভিউতে একটি সাধারণ প্রশ্ন করা হয়: "যদি Getter/Setter দিয়ে শুধু ডেটা রিড আর রাইট-ই করতে হয়, 
 * তবে সরাসরি ভ্যারিয়েবলগুলোকে public করে দিলেই তো হয়, এতো কোড লেখার দরকার কী?"
 * 
 * এর প্রধান কারণ হলো: Validation (ভ্যালিডেশন বা ইনপুট যাচাই)।
 * - যদি ভ্যারিয়েবলটি `public` থাকে, তবে যে কেউ ভুল বা অবৈধ মান (যেমন- বয়স নেগেটিভ) সেট করে দিতে পারে।
 * - কিন্তু `private` রেখে Setter এর মাধ্যমে মান নিলে, আমরা Setter এর ভেতরে `if-else` লজিক লিখে 
 *   যাচাই করতে পারি যে মানটি সঠিক কিনা। যদি ভুল মান আসে, আমরা তা বাতিল (reject) করে দিতে পারি।
 */