#include <iostream>
#include <string>
#include <vector>

using namespace std;

// লেভেল ১: Base UI Class
class Widget {
protected:
    int width, height;

public:
    Widget(int w, int h) : width(w), height(h) {}

    // স্ক্রিনে ড্র করার জন্য পিওর ভার্চুয়াল মেথড
    virtual void draw() const = 0;
    virtual ~Widget() {}
};

// লেভেল ২: Button Class
class Button : public Widget {
private:
    string label;

public:
    Button(int w, int h, string l) : Widget(w, h), label(l) {}

    void draw() const override {
        cout << "[Button] Drawing button \"" << label << "\" of size (" << width << "x" << height << ")" << endl;
    }
};

// লেভেল ২: TextBox Class
class TextBox : public Widget {
private:
    string placeholder;

public:
    TextBox(int w, int h, string ph) : Widget(w, h), placeholder(ph) {}

    void draw() const override {
        cout << "[TextBox] Drawing text box with placeholder \"" << placeholder << "\" of size (" << width << "x" << height << ")" << endl;
    }
};

// লেভেল ২: Container Class (অন্যান্য উইজেটদের ধারণকারী ফ্রেম বা প্যানেল)
class Container : public Widget {
private:
    vector<Widget*> components;

public:
    Container(int w, int h) : Widget(w, h) {}

    // কন্টেইনারে নতুন উইজেট অ্যাড করা
    void addWidget(Widget* w) {
        components.push_back(w);
    }

    void draw() const override {
        cout << "[Container] Drawing parent Panel of size (" << width << "x" << height << ")" << endl;
        cout << "--- Panel Components Start ---" << endl;
        for (const Widget* w : components) {
            w->draw(); // পলিমরফিক ড্র কল হচ্ছে
        }
        cout << "--- Panel Components End ---" << endl;
    }

    ~Container() {
        for (Widget* w : components) {
            delete w;
        }
    }
};

int main() {
    cout << "--- GUI Component Hierarchy Simulation ---" << endl;

    // একটি মেইন উইন্ডো/প্যানেল কন্টেইনার তৈরি
    Container window(800, 600);

    // প্যানেলে রাখার জন্য উইজেট তৈরি করা
    Button* submitBtn = new Button(100, 30, "Submit");
    TextBox* emailInput = new TextBox(300, 40, "Enter your email");

    window.addWidget(emailInput);
    window.addWidget(submitBtn);

    // মেইন উইন্ডো রেন্ডার/ড্র করা
    window.draw();

    return 0;
}



























/**
 * Topic: GUI Component Hierarchy (Domain Modeling & UI Frameworks)
 * File: 19_GUI_Component_Hierarchy.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো UI ফ্রেমওয়ার্ক (যেমন Qt, GTK, Android SDK) তৈরি করতে GUI Component Hierarchy ব্যবহার করা হয়।
 * 
 * জেনারেশন লেভেল:
 *              [ Widget ] (Base / Component)
 *             /    |     \
 *      [ Button ] [TextBox] [ Container ] (Hierarchical)
 * 
 * রুলস:
 * ১. `Widget` হলো সমস্ত UI উপাদানের প্যারেন্ট ক্লাস, যাতে পজিশন এবং সাইজ ট্র্যাক করা থাকে।
 * ২. `Button` এবং `TextBox` হলো চাইল্ড নোড যারা স্ক্রিনে ড্র হওয়ার সময় তাদের নিজস্ব মেকানিজম বা লেবেল দেখায়।
 * ৩. `Container` হলো একটি বিশেষ উইজেট যা নিজের ভেতর অন্য সমস্ত উইজেটের গ্রুপ রাখতে পারে এবং সবাইকে একসাথে ড্র করতে পারে।
 */