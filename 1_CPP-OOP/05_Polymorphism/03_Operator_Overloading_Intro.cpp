#include <iostream>

using namespace std;

class Complex {
private:
    double real;
    double imag;

public:
    Complex(double r = 0, double i = 0) : real(r), imag(i) {}

    // '+' অপারেটর ওভারলোড করা হচ্ছে
    // এটি প্যারামিটার হিসেবে আরেকটি Complex অবজেক্ট নেবে এবং নতুন একটি Complex অবজেক্ট রিটার্ন করবে।
    Complex operator + (const Complex& other) {
        Complex temp;
        temp.real = this->real + other.real;
        temp.imag = this->imag + other.imag;
        return temp;
    }

    void display() const {
        cout << real << " + " << imag << "i" << endl;
    }
};

int main() {
    cout << "--- Operator Overloading (Complex Addition) ---" << endl;

    Complex c1(3.4, 2.5); // ৩.৪ + ২.৫i
    Complex c2(1.6, 4.5); // ১.৬ + ৪.৫i

    // '+' অপারেটর ওভারলোড করার কারণে আমরা সরাসরি অবজেক্ট দুটিকে যোগ করতে পারছি!
    // ব্যাকগ্রাউন্ডে এটি মূলত `c1.operator+(c2)` ফাংশনটি কল করছে।
    Complex result = c1 + c2;

    cout << "Complex 1: "; c1.display();
    cout << "Complex 2: "; c2.display();
    cout << "Result (c1 + c2): "; result.display(); // ৫.০ + ৭.০i হওয়া উচিত

    return 0;
}



























/**
 * Topic: Operator Overloading Introduction (Compile-Time Polymorphism)
 * File: 03_Operator_Overloading_Intro.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ বিল্ট-ইন ডেটা টাইপগুলোর জন্য অপারেটরগুলো (+, -, *, / ইত্যাদি) ডিফাইন করা থাকে। 
 * কিন্তু আমরা যদি ইউজার-ডিফাইনড অবজেক্টের (যেমন দুটি Complex Number বা Matrix বা Vector) মধ্যে যোগ বা বিয়োগ 
 * করতে চাই, তবে কম্পাইলার সরাসরি তা করতে পারে না।
 * 
 * Operator Overloading:
 * - এর মাধ্যমে আমরা C++ এর বিদ্যমান অপারেটরগুলোর আচরণ ইউজার-ডিফাইনড টাইপের জন্য কাস্টমাইজ বা নতুন রূপ দিতে পারি।
 * - এটি করার জন্য `operator` কি-ওয়ার্ড ব্যবহার করতে হয়।
 * - সিনট্যাক্স: `ReturnType operator Symbol (Arguments) { ... }`
 */