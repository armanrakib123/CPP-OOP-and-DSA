#include <iostream>
#include <string>

using namespace std;

// ১. Single Base Class
class Shape {
protected: // protected থাকায় চাইল্ড ক্লাসগুলো সরাসরি এক্সেস পাবে
    string color;

public:
    void setColor(string c) {
        color = c;
    }
    
    void showColor() {
        cout << "Color of the shape is: " << color << endl;
    }
};

// ২. First Derived Class
// Shape কে ইনহেরিট করছে
class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r) {
        radius = r;
    }
    void calculateArea() {
        cout << "[Circle] Area: " << (3.1416 * radius * radius) << endl;
    }
};

// ৩. Second Derived Class
// এটিও Shape কেই ইনহেরিট করছে (Hierarchical)
class Rectangle : public Shape {
private:
    double length, width;

public:
    Rectangle(double l, double w) {
        length = l;
        width = w;
    }
    void calculateArea() {
        cout << "[Rectangle] Area: " << (length * width) << endl;
    }
};

int main() {
    cout << "--- Hierarchical Inheritance Example ---" << endl;

    // Circle অবজেক্ট
    Circle myCircle(5.0);
    myCircle.setColor("Red"); // Shape ক্লাস থেকে ইনহেরিট করা মেথড
    myCircle.showColor();
    myCircle.calculateArea();

    cout << "----------------------" << endl;

    // Rectangle অবজেক্ট
    Rectangle myRect(4.0, 5.0);
    myRect.setColor("Blue"); // Shape ক্লাস থেকে ইনহেরিট করা মেথড
    myRect.showColor();
    myRect.calculateArea();

    return 0;
}



























/**
 * Topic: Hierarchical Inheritance
 * File: 03_Hierarchical_Inheritance.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Hierarchical Inheritance (হায়ারার্কিকাল ইনহেরিটেন্স) হলো এমন একটি ইনহেরিটেন্স যেখানে 
 * একটি মাত্র Base Class থাকে এবং একাধিক Derived Class সেই একই Base Class কে ইনহেরিট করে।
 * 
 * লজিক:
 * - `Base` (যেমন: Shape/আকৃতি)
 * - `Child 1` (যেমন: Circle) -> Inherits `Base`
 * - `Child 2` (যেমন: Rectangle) -> Inherits `Base`
 * 
 * এর মাধ্যমে একটি সাধারণ লজিককে (যেমন: কালার সেট করা) আমরা বিভিন্ন ক্লাসের মধ্যে শেয়ার করতে পারি।
 */