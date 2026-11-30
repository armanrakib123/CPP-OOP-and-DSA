#include <iostream>
#include <vector>

using namespace std;

class ParkingSystem {
private:
    // ৩ ধরনের গাড়ির জন্য স্লটের হিসেব রাখতে ভেক্টর ব্যবহার করছি।
    // যেহেতু carType যথাক্রমে ১, ২, এবং ৩ দ্বারা চিহ্নিত, আমরা সাইজ ৪ এর একটি ভেক্টর নেব 
    // যাতে সরাসরি ১-বেসড ইনডেক্সিং (index 1 = Big, index 2 = Medium, index 3 = Small) ব্যবহার করা যায়।
    vector<int> slots;

public:
    // কনস্ট্রাক্টর: স্লটের প্রারম্ভিক সংখ্যা সেট করা হচ্ছে
    ParkingSystem(int big, int medium, int small) {
        slots = {0, big, medium, small}; // ০ ইনডেক্সটি ডামি হিসেবে থাকবে
    }

    // কার যোগ করার মেথড
    bool addCar(int carType) {
        // যদি নির্দিষ্ট কার টাইপের স্লট সংখ্যা ০ এর চেয়ে বেশি থাকে
        if (slots[carType] > 0) {
            slots[carType]--; // একটি স্লট কমে গেল
            return true;
        }
        return false; // স্লট খালি নেই
    }
};

int main() {
    // পার্কিং লট তৈরি: ১টি Big, ১টি Medium, এবং ০টি Small স্লট নিয়ে
    ParkingSystem parkingSystem(1, 1, 0);

    cout << "--- Parking Simulation Started ---" << endl;

    // ১. একটি Big কার পার্ক করার চেষ্টা (carType = 1)
    cout << "Add Big Car   : " << (parkingSystem.addCar(1) ? "Success (True)" : "Failed (False)") << endl;

    // ২. আরেকটি Big কার পার্ক করার চেষ্টা -> ব্যর্থ হওয়া উচিত (স্লট শেষ)
    cout << "Add Big Car   : " << (parkingSystem.addCar(1) ? "Success (True)" : "Failed (False)") << endl;

    // ৩. একটি Medium কার পার্ক করার চেষ্টা (carType = 2) -> সফল হওয়া উচিত
    cout << "Add Medium Car: " << (parkingSystem.addCar(2) ? "Success (True)" : "Failed (False)") << endl;

    // ৪. একটি Small কার পার্ক করার চেষ্টা (carType = 3) -> ব্যর্থ হওয়া উচিত (শুরুতেই ০টি ছিল)
    cout << "Add Small Car : " << (parkingSystem.addCar(3) ? "Success (True)" : "Failed (False)") << endl;

    return 0;
}






















/**
 * Topic: Class Design - LeetCode 1603 (Design Parking System)
 * File: 23_Design_Parking_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1603 (Design Parking System) প্রবলেম। 
 * আমাদের একটি পার্কিং লট ডিজাইন করতে হবে যেখানে ৩ ধরনের গাড়ি পার্ক করা যায়: 
 * ১. Big (বড় গাড়ি) - কোড: 1
 * ২. Medium (মাঝারি গাড়ি) - কোড: 2
 * ৩. Small (ছোট গাড়ি) - কোড: 3
 * 
 * কাজ:
 * - কনস্ট্রাক্টরে প্রতি ক্যাটাগরির পার্কিং স্লটের সংখ্যা দিয়ে ইনিশিয়ালাইজ করতে হবে।
 * - `addCar(carType)` মেথড কল করলে চেক করতে হবে ওই ক্যাটাগরির কোনো স্লট খালি আছে কিনা। 
 *   খালি থাকলে ১টি স্লট বুক হবে এবং true রিটার্ন করবে, নতুবা false.
 * 
 * FAANG Clean Code Practice:
 * - হার্ডকোডেড ভ্যালু ব্যবহার না করে আমরা একটি সুন্দর ১-বেসড ইনডেক্সিং বা অ্যারে ব্যবহার করব 
 *   যাতে কোডের রিডাবিলিটি বৃদ্ধি পায় এবং ব্র্যাঞ্চিং কম হয় (Avoid redundant if-else nested blocks).
 */