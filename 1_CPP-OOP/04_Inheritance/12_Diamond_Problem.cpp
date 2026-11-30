#include <iostream>
using namespace std;

// ১. সুপার ক্লাস
class A {
public:
    void display() {
        cout << "Class A: display() called." << endl;
    }
};

// ২. ক্লাস B (ভার্চুয়ালি ইনহেরিট করছে A কে)
class B : virtual public A {
    // virtual ছাড়া Diamond Problem হবে
};

// ৩. ক্লাস C (ভার্চুয়ালি ইনহেরিট করছে A কে)
class C : virtual public A {
    // virtual ছাড়া Diamond Problem হবে
};

// ৪. ক্লাস D (B এবং C উভয়কে ইনহেরিট করছে)
class D : public B, public C {
public:
    void callDisplay() {
        // যদি B এবং C ভার্চুয়ালি ইনহেরিট না করত, তবে নিচের লাইনে কম্পাইলার এরর দিত:
        // "request for member 'display' is ambiguous"
        display(); 
    }
};

int main() {
    cout << "--- Diamond Problem Resolution ---" << endl;
    
    D obj;
    
    // কোনো অ্যাম্বিগুইটি ছাড়াই ক্লাস A এর মেথড কল হচ্ছে
    obj.callDisplay();

    return 0;
}


























/**
 * Topic: The Diamond Problem in C++
 * File: 12_Diamond_Problem.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Diamond Problem (ডায়মন্ড প্রবলেম) হলো একাধিক উত্তরাধিকারের (Multiple Inheritance) একটি ক্লাসিক্যাল সমস্যা।
 * 
 * ডায়মন্ড স্ট্রাকচার:
 *        [ A ]  (Base)
 *       /     \
 *     [B]     [C]  (Derived from A)
 *       \     /
 *        [ D ]  (Derived from B and C)
 * 
 * সমস্যাটি কী?
 * - যদি A ক্লাসে একটি মেথড থাকে `display()`, এবং B ও C তা ইনহেরিট করে।
 * - D যখন B এবং C দুটোকেই ইনহেরিট করবে, তখন D এর কাছে `display()` মেথডের দুটি কপি চলে আসবে!
 * - এখন `D` অবজেক্ট থেকে `display()` কল করলে কম্পাইলার কনফিউজড হয়ে যায় যে সে কোন পাথ (Path) দিয়ে কল করবে 
 *   (D -> B -> A নাকি D -> C -> A)। একেই বলে "Ambiguity Error"।
 * 
 * সমাধান:
 * - B এবং C ক্লাস ইনহেরিট করার সময় `virtual` কিওয়ার্ড ব্যবহার করলে এই সমস্যার সমাধান হয়।
 */