#include <iostream>
#include <string>

using namespace std;

class Buffer {
private:
    int* data;
    int size;

public:
    // ১. সাধারণ প্যারামিটারাইজড কনস্ট্রাক্টর
    Buffer(int s) {
        size = s;
        data = new int[size]; // হিপ মেমরিতে অ্যারে তৈরি
        cout << "[Constructor] Allocated buffer of size " << size << " at address: " << data << endl;
    }

    // ২. ডেস্ট্রাক্টর: ডাইনামিক মেমরি মুক্ত করতে
    ~Buffer() {
        if (data != nullptr) {
            cout << "[Destructor] Deallocating buffer memory at address: " << data << endl;
            delete[] data;
        } else {
            cout << "[Destructor] Destructor called for empty buffer (moved out)." << endl;
        }
    }

    // ৩. কপি কনস্ট্রাক্টর (Deep Copy - ধীরগতির)
    Buffer(const Buffer &other) {
        size = other.size;
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
        cout << "[Copy Constructor] Deep copied buffer of size " << size << " at address: " << data << endl;
    }

    // ৪. মুভ কনস্ট্রাক্টর (Resource Theft - অত্যন্ত দ্রুতগতির, O(1) time)
    // 'other' অবজেক্টটি একটি Rvalue (অস্থায়ী অবজেক্ট)
    Buffer(Buffer &&other) noexcept {
        // ১. অন্যান্য রিসোর্স কপি
        size = other.size;
        // ২. সরাসরি অরিজিনাল পয়েন্টার চুরি করা (কোনো নতুন allocation নেই)
        data = other.data; 

        // ৩. গুরুত্বপূর্ণ ধাপ: অন্য অবজেক্টের পয়েন্টার শূন্য করা যাতে অন্য ডেস্ট্রাক্টর এই মেমরি ডিলিট না করে দেয় (Double-free crash protection)
        other.data = nullptr;
        other.size = 0;

        cout << "[Move Constructor] Moved buffer of size " << size << " from address: " << data << endl;
    }
};

int main() {
    cout << "--- Creating buf1 (Original) ---" << endl;
    Buffer buf1(100000); // বড় বাফার

    cout << "\n--- Creating buf2 using Copy Constructor (Deep Copy) ---" << endl;
    Buffer buf2(buf1); // কপি কনস্ট্রাক্টর কল হবে (ধীরগতির)

    cout << "\n--- Creating buf3 using Move Constructor (Resource Transfer) ---" << endl;
    // std::move(buf1) ব্যবহারের মাধ্যমে আমরা buf1 কে সাময়িকভাবে Rvalue তে রূপান্তর করি 
    // যাতে মুভ কনস্ট্রাক্টর কল হতে পারে। এরপর buf1 আর ব্যবহারযোগ্য থাকবে না।
    Buffer buf3(std::move(buf1)); 

    cout << "\n--- Ending Main ---" << endl;
    return 0;
}







































/**
 * Topic: Move Constructor (C++11 Optimization)
 * File: 04_Move_Constructor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Move Constructor হলো মডার্ন C++ (C++11) এর সবচেয়ে শক্তিশালী ফিচারগুলোর একটি, যা FAANG ইন্টারভিউতে 
 * মেমরি অপ্টিমাইজেশনের জন্য গভীরভাবে জিজ্ঞাসা করা হয়।
 * 
 * ১. কেন Move Constructor প্রয়োজন?
 *    - ধরি আমাদের একটি ক্লাস আছে যা বড় মেমরি বা বাফার হোল্ড করে (যেমন- ডাইনামিক অ্যারে)। 
 *    - যখন আমরা কোনো অস্থায়ী/টেম্পোরারি অবজেক্ট (Rvalue) থেকে আরেকটি অবজেক্ট তৈরি করি, তখন কপি কনস্ট্রাক্টর 
 *      পুরো অ্যারেটি নতুন জায়গায় কপি করে (Deep Copy), যা অনেক সময় নেয়।
 *    - Move Constructor কপি না করে সরাসরি টেম্পোরারি অবজেক্টের মেমরি পয়েন্টারটিকে "চুরি" (Steal/Transfer) করে নেয় 
 *      এবং টেম্পোরারি অবজেক্টের পয়েন্টারটিকে `nullptr` করে দেয়। এর ফলে কোনো নতুন মেমরি এলোকেশন ও কপি ছাড়াই 
 *      রিসোর্স ট্রান্সফার হয়ে যায়। একে "Shallow Copy with Ownership Transfer" বলা যায়।
 * 
 * ২. Rvalue Reference (`&&`):
 *    - `&&` দিয়ে আমরা টেম্পোরারি অবজেক্ট বা Rvalue কে নির্দেশ করি।
 *    - সিনট্যাক্স: `ClassName(ClassName &&other) noexcept`
 *    - `noexcept` কি-ওয়ার্ড ব্যবহার করা বেস্ট প্র্যাকটিস যাতে ভেক্টর রিসাইজ করার সময় কম্পাইলার নিরাপদভাবে মুভ করতে পারে।
 */