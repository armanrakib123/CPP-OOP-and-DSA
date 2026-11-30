#include <iostream>

using namespace std;

class Thermometer {
private:
    // ইন্টারনাল রিপ্রেজেন্টেশন: ডেটা ফারেনহাইটে স্টোর করা হয়। 
    // এটি বাইরের কারো জানার দরকার নেই।
    double tempFahrenheit;

    // ফারেনহাইট থেকে সেলসিয়াসে কনভার্ট করার প্রাইভেট হেল্পার
    double toCelsius(double f) {
        return (f - 32.0) * 5.0 / 9.0;
    }

    // সেলসিয়াস থেকে ফারেনহাইটে কনভার্ট করার প্রাইভেট হেল্পার
    double toFahrenheit(double c) {
        return (c * 9.0 / 5.0) + 32.0;
    }

public:
    Thermometer() {
        tempFahrenheit = 32.0; // ডিফল্ট 0°C
    }

    // Setter: ব্যবহারকারী ভাবছে সে সেলসিয়াসে ডেটা সেভ করছে
    void setTemperatureCelsius(double celsius) {
        // কিন্তু ভেতরে তা ফারেনহাইটে কনভার্ট হয়ে সেভ হচ্ছে
        tempFahrenheit = toFahrenheit(celsius);
    }

    // Getter: ব্যবহারকারী ভাবছে সে সেলসিয়াসে ডেটা পড়ছে
    double getTemperatureCelsius() {
        // ভেতরে ফারেনহাইট থেকে সেলসিয়াসে কনভার্ট করে রিটার্ন করা হচ্ছে
        return toCelsius(tempFahrenheit);
    }
};

int main() {
    Thermometer myThermo;

    // ১. সেলসিয়াসে তাপমাত্রা সেট করছি
    cout << "Setting temperature to 25.0 degree Celsius..." << endl;
    myThermo.setTemperatureCelsius(25.0);

    // ২. সেলসিয়াসেই তাপমাত্রা পড়ছি
    cout << "Reading temperature: " << myThermo.getTemperatureCelsius() << " degree Celsius" << endl;

    // ব্যবহারকারী (main function) জানেই না যে ক্লাসের ভেতরে ডেটা ফারেনহাইটে (77.0 F) সেভ হয়ে আছে!
    // এভাবেই ক্লাসের ইন্টারনাল ইমপ্লিমেন্টেশন লুকিয়ে রাখাই হলো Data Hiding.

    return 0;
}























/**
 * Topic: Data Hiding
 * File: 03_Data_Hiding.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Data Hiding (ডেটা হাইডিং) হলো এনক্যাপসুলেশনের একটি অ্যাডভান্সড কনসেপ্ট।
 * এর অর্থ হলো— ক্লাসের ভেতরে ডেটা কীভাবে বা কোন ফরম্যাটে সেভ করা আছে, তা ক্লাসের ব্যবহারকারীকে (user of the class) 
 * জানতে দেওয়া হয় না। ব্যবহারকারী শুধু পাবলিক ইন্টারফেস (Getter/Setter) ব্যবহার করে।
 * 
 * উদাহরণ:
 * ধরুন, একটি থার্মোমিটার ক্লাস রয়েছে। এটি ব্যবহারকারীর কাছ থেকে সেলসিয়াস (Celsius) এককে তাপমাত্রা নেয় 
 * এবং সেলসিয়াসেই আউটপুট দেয়। কিন্তু ক্লাসের ভেতরে (ইন্টারনাল স্টোরেজ) ডেটা ফারেনহাইট (Fahrenheit) এককে 
 * সেভ করা থাকতে পারে। ব্যবহারকারী ঘুণাক্ষরেও টের পাবে না যে ভেতরে কনভার্সন হচ্ছে! 
 * এটাই হলো ডেটা হাইডিং।
 */