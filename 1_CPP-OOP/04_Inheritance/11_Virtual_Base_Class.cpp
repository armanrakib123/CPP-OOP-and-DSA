#include <iostream>
#include <string>

using namespace std;

// মেইন প্যারেন্ট ক্লাস (Grandparent)
class Component {
public:
    string componentID;
    
    Component() {
        componentID = "COMP-BASE";
        cout << "[Component] Default constructor called." << endl;
    }
};

// intermediate চাইল্ড ১ - ভার্চুয়ালি ইনহেরিট করছে Component কে
class GraphicCard : virtual public Component {
public:
    GraphicCard() {
        cout << "[GraphicCard] Constructor called." << endl;
    }
};

// intermediate চাইল্ড ২ - ভার্চুয়ালি ইনহেরিট করছে Component কে
class SoundCard : virtual public Component {
public:
    SoundCard() {
        cout << "[SoundCard] Constructor called." << endl;
    }
};

// ফাইনাল চাইল্ড (Grandchild) - দুটি ক্লাসকেই ইনহেরিট করছে
class Computer : public GraphicCard, public SoundCard {
public:
    Computer() {
        cout << "[Computer] Constructor called." << endl;
    }
    
    void printID() {
        // 'virtual' ব্যবহারের কারণে componentID সরাসরি এক্সেস করা যাচ্ছে কোনো অ্যাম্বিগুইটি বা ডুপ্লিকেশন ছাড়া।
        cout << "Component ID: " << componentID << endl;
    }
};

int main() {
    cout << "--- Creating Computer Object ---" << endl;
    Computer myPC;
    
    // মেইন প্যারেন্টের আইডি প্রিন্ট
    myPC.printID();

    return 0;
}





























/**
 * Topic: Virtual Base Class
 * File: 11_Virtual_Base_Class.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * C++ এ একাধিক ইনহেরিটেন্স ব্যবহারের সময় একটি বড় সমস্যা হতে পারে মেমরি ডুপ্লিকেশন (Memory Duplication)।
 * একে সমাধান করার জন্য `virtual` বেস ক্লাস ব্যবহার করা হয়।
 * 
 * ভার্চুয়াল বেস ক্লাস (Virtual Base Class) কী?
 * - যখন কোনো ক্লাসের চাইল্ড ক্লাসগুলো নিজেরা ইনহেরিট হওয়ার সময় `virtual` কি-ওয়ার্ড ব্যবহার করে, 
 *   তখন গ্র্যান্ডচাইল্ড ক্লাসের কাছে ঐ সবচেয়ে মেইন প্যারেন্টের শুধুমাত্র একটিমাত্র কপি (Single Shared Instance) পৌঁছায়।
 * 
 * সিনট্যাক্স: `class Child : virtual public Parent { ... };`
 * 
 * সুবিধা:
 * - এটি মেমোরি বাঁচায়।
 * - মেম্বার অ্যাক্সেসের দ্ব্যর্থতা (Ambiguity) দূর করে।
 */