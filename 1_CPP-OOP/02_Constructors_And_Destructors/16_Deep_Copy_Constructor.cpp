#include <iostream>

using namespace std;

class Deep {
private:
    int* dataPtr; // হিপ মেমরি পয়েন্টার

public:
    // কনস্ট্রাক্টর
    Deep(int val) {
        dataPtr = new int(val);
        cout << "[Constructor] Allocated pointer at: " << dataPtr << " with value: " << *dataPtr << endl;
    }

    // কাস্টম কপি কনস্ট্রাক্টর (Deep Copy)
    Deep(const Deep &other) {
        // ১. নতুন মেমরি বরাদ্দ (Fresh Heap Allocation)
        dataPtr = new int; 
        
        // ২. ডেটা কপি করা (Copying the value, not the pointer address)
        *dataPtr = *(other.dataPtr); 
        
        cout << "[Copy Constructor] Deep Copied pointer at: " << dataPtr << " with value: " << *dataPtr << endl;
    }

    // ডেস্ট্রাক্টর
    ~Deep() {
        cout << "[Destructor] Deallocating pointer at: " << dataPtr << endl;
        delete dataPtr; // মেমরি ক্লিয়ার
    }

    void setValue(int val) {
        *dataPtr = val;
    }

    void display() {
        cout << "Address: " << dataPtr << " | Value: " << *dataPtr << endl;
        cout << "--------------------------------------------------------" << endl;
    }
};

int main() {
    cout << "Creating original object obj1:" << endl;
    Deep obj1(10);
    obj1.display();

    // কপি কনস্ট্রাক্টর কল করে ডিপ কপি করছি
    cout << "Creating obj2 as a copy of obj1:" << endl;
    Deep obj2 = obj1;
    obj2.display();
    // লক্ষ্য করুন: দুটি অবজেক্টের মেমরি অ্যাড্রেস সম্পূর্ণ ভিন্ন!

    // obj2 এর মান চেঞ্জ করলে obj1 এ কোনো প্রভাব পড়বে না
    cout << "Modifying obj2 value to 99..." << endl;
    obj2.setValue(99);

    cout << "\nVerifying values:" << endl;
    cout << "obj1 Details: "; obj1.display(); // মান ১০ থাকবে
    cout << "obj2 Details: "; obj2.display(); // মান ৯৯ হবে

    cout << "Leaving main. Both destructors will execute safely without crashes." << endl;
    return 0;
}






























/**
 * Topic: Deep Copy Constructor
 * File: 16_Deep_Copy_Constructor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা C++ এর মেমরি সুরক্ষার অত্যন্ত গুরুত্বপূর্ণ টপিক 'Deep Copy' নিয়ে আলোচনা করব।
 * 
 * ১. Deep Copy কী?
 *    - যখন কোনো ক্লাসের মেম্বার হিসেবে ডাইনামিকালি বরাদ্দকৃত মেমরি (পয়েন্টার) থাকে, তখন কপি করার সময় 
 *      শুধুমাত্র মেমরি অ্যাড্রেস কপি করার পরিবর্তে (যা Shallow Copy), হিপ মেমরিতে নতুন একটি জায়গা বরাদ্দ করা 
 *      এবং অরিজিনাল মেমরির ডেটাগুলো সেখানে কপি করাই হলো Deep Copy।
 * 
 * ২. কেন Deep Copy প্রয়োজন?
 *    - ডিপ কপি নিশ্চিত করে যে কপি করা অবজেক্টটি এবং অরিজিনাল অবজেক্টটি সম্পূর্ণ আলাদা হিপ মেমরি স্পেস ব্যবহার করছে। 
 *      একটি ধ্বংস হলেও অন্যটি কোনোভাবেই ক্ষতিগ্রস্ত বা ক্র্যাশ হবে না।
 * 
 * ৩. কোডে ইমপ্লিমেন্টেশন:
 *    - কপি কনস্ট্রাক্টরে `new` কী-ওয়ার্ড দিয়ে নতুন মেমরি বরাদ্দ করে ডেটা কপি করা হয়েছে।
 */