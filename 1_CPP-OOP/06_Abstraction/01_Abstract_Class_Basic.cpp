#include <iostream>
#include <string>
using namespace std;


class CoffeeMachine {
public:
    virtual void brewCoffee() = 0;

    void turnOn() {
        cout << "Power ON. Warming up..." << endl;
    }
    
    virtual ~CoffeeMachine() {}
};

class EspressoMachine : public CoffeeMachine {
private:
    void grindBeans() {
        cout << "Grinding dark roast espresso beans..." << endl;
    }
    
    void boilWater() {
        cout << "Boiling water to 92 degrees Celsius..." << endl;
    }
    
    void extractEspresso() {
        cout << "Extracting rich espresso under 9 bars of pressure..." << endl;
    }

public:
    void brewCoffee() override {
        cout << "Starting brewing process:" << endl;
        grindBeans();
        boilWater();
        extractEspresso();
        cout << "Your Espresso is ready! ☕" << endl;
    }
};

int main() {
    cout << "--- Abstraction Basics ---" << endl;


    CoffeeMachine* myMachine = new EspressoMachine();

    myMachine->turnOn();
    
    // ইউজার শুধু একটি সিম্পল মেথড কল করবে (Abstraction in action)
    myMachine->brewCoffee();

    delete myMachine;
    return 0;
}























// ইউজার শুধু জানে যে তার একটি কফি মেশিন আছে। 
// তাকে কফি বানানোর ভেতরের প্রসেস নিয়ে ভাবতে হবে না।


/**
 * Topic: Abstraction Basics (Abstract Class)
 * 
 * অ্যাবস্ট্রাকশন কী?
 * - অ্যাবস্ট্রাকশন মানে হলো "জটিল ভেতরের লজিক বা ইমপ্লিমেন্টেশন ডিটেইলস লুকিয়ে রেখে 
 *   শুধুমাত্র প্রয়োজনীয় এবং সহজ ইন্টারফেস বা ফিচার বাইরের দুনিয়াকে দেখানো।"
 * - যেমন: আপনি যখন কফি মেশিনের বোতাম চাপেন, কফি বের হয়ে আসে। মেশিনের ভেতরে কীভাবে 
 *   পানি গরম হচ্ছে বা কফি মিক্স হচ্ছে তা আপনার জানার দরকার নেই। এটিই অ্যাবস্ট্রাকশন।
 * 
 * C++ এ অ্যাবস্ট্রাকশন কীভাবে করা হয়?
 * - C++ এ অ্যাবস্ট্রাকশন অর্জন করার সবচেয়ে ভালো উপায় হলো Abstract Class এবং Pure Virtual Function ব্যবহার করা।
 */




// ১. ~ (Tilde) এর মানে কী?
// C++-এ ~ চিহ্নটি Destructor বোঝায়।

// class CoffeeMachine {
// public:
//     ~CoffeeMachine() {
//         cout << "Destructor Called";
//     }
// };


//  ~CoffeeMachine()  CoffeeMachine class-এর Destructor।