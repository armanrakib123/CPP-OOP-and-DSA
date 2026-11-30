#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ১. Abstract Base Class
class Shape {
protected:
    string shapeName;

public:
    Shape(string name) : shapeName(name) {}

    // পিওর ভার্চুয়াল মেথড
    virtual double getArea() const = 0;

    string getName() const { return shapeName; }
    virtual ~Shape() {}
};

// ২. Circle Class (বৃত্ত)
class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r) : Shape("Circle"), radius(r) {}

    double getArea() const override {
        return 3.14159 * radius * radius;
    }
};

// ৩. Rectangle Class (আয়তক্ষেত্র)
class Rectangle : public Shape {
private:
    double length, width;

public:
    Rectangle(double l, double w) : Shape("Rectangle"), length(l), width(w) {}

    double getArea() const override {
        return length * width;
    }
};

// টোটাল এরিয়া হিসাব করার পলিমরফিক ফাংশন
double calculateTotalArea(const vector<Shape*>& shapes) {
    double totalArea = 0;
    for (const Shape* s : shapes) {
        totalArea += s->getArea(); // ডাইনামিক ডিসপ্যাচ
    }
    return totalArea;
}

int main() {
    cout << "--- Shape Area Calculator (Polymorphism) ---" << endl;

    // ভিন্ন ভিন্ন আকারের অবজেক্ট তৈরি
    Circle c1(5.0);        // Area: ~78.54
    Rectangle r1(4.0, 6.0); // Area: 24.0
    Circle c2(2.0);        // Area: ~12.57

    // পলিমরফিক ভেক্টরে এড্রেস রাখা
    vector<Shape*> shapes = {&c1, &r1, &c2};

    // ইন্ডিভিজুয়াল এরিয়া প্রিন্ট
    for (const Shape* s : shapes) {
        cout << s->getName() << " Area: " << s->getArea() << endl;
    }

    // টোটাল এরিয়া ক্যালকুলেশন
    double total = calculateTotalArea(shapes);
    cout << "\nTotal Area of all shapes: " << total << endl;

    return 0;
}



























/**
 * Topic: Polymorphic Shape Area Calculator (Domain Modeling)
 * File: 14_Shape_Area_Calculator.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা জ্যামিতিক অবজেক্ট (Shapes) এবং তাদের ক্ষেত্রফল (Area) হিসাব করার পলিমরফিক সিস্টেম তৈরি করব।
 * 
 * জেনারেশন লেভেল:
 *              [ Shape ] (Abstract Base)
 *             /        \
 *       [ Circle ]   [ Rectangle ]
 * 
 * রুলস:
 * ১. `Shape` এ পিওর ভার্চুয়াল মেথড `getArea()` এবং নাম রিটার্ন করার মেথড থাকবে।
 * ২. `Circle` ও `Rectangle` ক্লাস তাদের নিজস্ব সুত্রানুযায়ী `getArea()` ওভাররাইড করবে।
 * ৩. একটি পলিমরফিক লুপে আমরা সব অবজেক্টের মোট ক্ষেত্রফল হিসাব করে বের করব।
 */