#include <iostream>
#include <string>

using namespace std;

class Citizen {
private:
    string nationalID; // এটি আমরা Read-Only করতে চাই
    string name;

public:
    // কনস্ট্রাক্টরের মাধ্যমে প্রথমবার মান সেট করা হচ্ছে
    Citizen(string nid, string citizenName) {
        nationalID = nid;
        name = citizenName;
    }

    // --- GETTERS ---
    string getNationalID() {
        return nationalID; // NID শুধু পড়া যাবে
    }

    string getName() {
        return name;
    }

    // --- SETTER ---
    // শুধুমাত্র নামের জন্য সেটার মেথড দেওয়া হলো (নাম পরিবর্তনযোগ্য)
    void setName(string newName) {
        name = newName;
        cout << "Name updated successfully!" << endl;
    }

    // লক্ষ্য করুন: 'setNationalID' নামে কোনো মেথড নেই। তাই এটি পরিবর্তন করা অসম্ভব!
};

int main() {
    // ১. অবজেক্ট তৈরি
    Citizen c1("NID-123456789", "Jamal Uddin");

    // ২. মান পড়া
    cout << "Citizen NID: " << c1.getNationalID() << " (Read-Only)" << endl;
    cout << "Citizen Name: " << c1.getName() << endl;

    // ৩. নাম পরিবর্তন করা সম্ভব (Setter আছে)
    cout << "\nUpdating Name..." << endl;
    c1.setName("Jamal Uddin Bhuiyan");

    // ৪. NID পরিবর্তন করার কোনো উপায় নেই!
    // c1.nationalID = "NID-999"; // Error! Private member.
    // c1.setNationalID("NID-999"); // Error! No such function exists.

    cout << "\nFinal Details -> NID: " << c1.getNationalID() << " | Name: " << c1.getName() << endl;

    return 0;
}




























/**
 * Topic: Read-Only Property
 * File: 05_Read_Only_Object.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ক্লাসের কোনো মেম্বার ভ্যারিয়েবলকে যদি আমরা "Read-Only" (শুধুমাত্র পড়ার যোগ্য) করতে চাই, 
 * তবে আমরা সেই ভ্যারিয়েবলের জন্য শুধুমাত্র 'Getter' মেথড তৈরি করব, কোনো 'Setter' মেথড রাখব না।
 * 
 * এর ফলে:
 * ১. কনস্ট্রাক্টর অবজেক্ট তৈরির সময় ভ্যারিয়েবলটির প্রাথমিক মান সেট করবে।
 * ২. বাইরের কোড Getter দিয়ে মানটি পড়তে পারবে।
 * ৩. কিন্তু যেহেতু কোনো Setter নেই, তাই বাইরের কেউ মানটি আর কখনো পরিবর্তন বা আপডেট করতে পারবে না।
 * 
 * ব্যবহার: ডাটাবেসের Primary Key (ID), ব্যবহারকারীর National ID নম্বর, কনফিগারেশন ফাইল ইত্যাদি ক্ষেত্রে এটি ব্যবহৃত হয়।
 */