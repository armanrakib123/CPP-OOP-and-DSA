#include <iostream>
#include <string>

using namespace std;

class ImageFile {
public:
    string filename;
    int width;
    int height;

    ImageFile(string filename, int width, int height) {
        this->filename = filename;
        this->width = width;
        this->height = height;
        cout << "[Constructor] Original Image '" << filename << "' loaded." << endl;
    }

    // ২. কাস্টম কপি কনস্ট্রাক্টর (Custom Copy Constructor)
    // 'const ImageFile &other' দিয়ে অরিজিনাল অবজেক্টকে রেফার করা হচ্ছে
    ImageFile(const ImageFile &other) {
        // উৎস অবজেক্ট থেকে মানগুলো নতুন অবজেক্টে কপি করা হচ্ছে
        this->filename = other.filename + "_copy";
        this->width = other.width;
        this->height = other.height;
        cout << "[Copy Constructor] Copied image from: " << other.filename << " to: " << this->filename << endl;
    }

    void displayInfo() {
        cout << "Image Name: " << filename << " | Resolution: " << width << "x" << height << endl;
        cout << "--------------------------------------------------------" << endl;
    }
};

int main() {
    ImageFile originalImg("photo.jpg", 1920, 1080);
    originalImg.displayInfo();

    cout << "\nCreating copiedImg using copy constructor..." << endl;
    ImageFile copiedImg = originalImg;
    copiedImg.displayInfo();

    cout << "Modifying copiedImg filename..." << endl;
    copiedImg.filename = "new_wallpaper.png";

    cout << "\nAfter modification check:" << endl;
    cout << "Original name: " << originalImg.filename << " (Unchanged)" << endl;
    cout << "Copied name  : " << copiedImg.filename << " (Changed)" << endl;

    return 0;
}



































// ২. কপি কনস্ট্রাক্টরের মাধ্যমে কপি অবজেক্ট তৈরি
// এটি 'ImageFile(const ImageFile &other)' কল করবে।

/**
 * Topic: Copy Constructor
 * File: 03_Copy_Constructor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Copy Constructor হলো একটি বিশেষ কনস্ট্রাক্টর যা বিদ্যমান (already existing) কোনো অবজেক্টের কপি হিসেবে 
 * নতুন একটি অবজেক্ট তৈরি করতে ব্যবহৃত হয়।
 * 
 * সিনট্যাক্স: `ClassName(const ClassName &other)`
 * 
 * ইন্টারভিউতে জিজ্ঞেস করা গুরুত্বপূর্ণ ৩টি প্রশ্ন (Top FAANG Interview Questions):
 * ১. প্যারামিটারটি কেন রেফারেন্স (`&`) দ্বারা পাস করতে হয়?
 *    - যদি আমরা রেফারেন্স না দিয়ে ভ্যালু পাস করতাম (`ClassName other`), তবে আর্গুমেন্ট পাস করার সময় নিজে থেকেই 
 *      আবার আরেকটি কপি তৈরির চেষ্টা হতো এবং সেটি আবার কপি কনস্ট্রাক্টর ডাকত। এভাবে ইনফিনিট রিকার্সন 
 *      (Infinite Recursion) তৈরি হয়ে প্রোগ্রাম ক্র্যাশ (Stack Overflow) করত।
 * ২. প্যারামিটারটি কেন কনস্ট (`const`) করা হয়?
 *    - যাতে কপি করার সময় ভুল করেও অরিজিনাল (উৎস) অবজেক্টের ডেটা এডিট বা নষ্ট হয়ে না যায় (Read-only protection)।
 * ৩. ডিফল্ট কপি কনস্ট্রাক্টর কী করে?
 *    - যদি আমরা কপি কনস্ট্রাক্টর না লিখি, C++ নিজে থেকে একটি তৈরি করে যা মেম্বার-টু-মেম্বার মান কপি করে।
 */