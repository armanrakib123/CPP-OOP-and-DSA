#include <iostream>
#include <string>

using namespace std;

class Point {
public:
    int x;
    int y;

    Point(int xVal, int yVal) {
        x = xVal;
        y = yVal;
        cout << "Constructor called for Point(" << x << ", " << y << ") at address: " << this << endl;
    }

    void display() {
        cout << "Coordinates: (" << x << ", " << y << ")" << endl;
    }
};

Point addPoints(const Point &p1, const Point &p2) {
    int newX = p1.x + p2.x;
    int newY = p1.y + p2.y;
    
    Point result(newX, newY);
    return result; 
}

Point createOrigin() {
    return Point(0, 0); 
}

int main() {
    Point pointA(10, 20);
    Point pointB(5, 15);
    cout << "-----------------------------------------------" << endl;

    cout << "\nCalling addPoints..." << endl;
    Point pointC = addPoints(pointA, pointB);
    pointC.display();
    cout << "Address of pointC in main: " << &pointC << endl;

    cout << "\nCalling createOrigin..." << endl;
    Point origin = createOrigin();
    origin.display();

    return 0;
}
































/**
 * Topic: Returning Objects from Functions
 * File: 14_Return_Object_From_Function.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা দেখব কীভাবে একটি ফাংশন থেকে কোনো অবজেক্ট রিটার্ন করা যায়। 
 * C++ এ যখন আমরা অবজেক্ট রিটার্ন করি, তখন ব্যাকগ্রাউন্ডে কী ঘটে এবং RVO (Return Value Optimization) কীভাবে কাজ করে তা জানা জরুরি।
 * 
 * শেখার বিষয়সমূহ:
 * ১. অবজেক্ট রিটার্ন টাইপের ফাংশন কীভাবে লিখতে হয়।
 * ২. আরভিও (RVO - Return Value Optimization): মডার্ন C++ কম্পাইলারগুলো খুব চালাক। 
 *    যখন আমরা ফাংশন থেকে অবজেক্ট ভ্যালু হিসেবে রিটার্ন করি, কম্পাইলার কোনো কপি না বানিয়ে সরাসরি মূল জায়গায় 
 *    অবজেক্টটি তৈরি করে। একে Copy Elision বলা হয়। এটি প্রোগ্রামের গতি বহুগুণ বাড়িয়ে দেয়।
 * ৩. ফ্যাক্টরি প্যাটার্নের মতো কাস্টম অবজেক্ট ক্রিয়েটর ফাংশন তৈরি করা।
 */