#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Interface for Image Processing
class IImageProcessor {
public:
    virtual void applyBlur(string imageName) = 0;
    virtual void compressImage(string imageName) = 0;
    virtual ~IImageProcessor() {}
};

// ২. Concrete Implementation using OpenCV (Open Source Computer Vision)
class OpenCVProcessor : public IImageProcessor {
public:
    void applyBlur(string imageName) override {
        cout << "[OpenCV] Loading image matrix for '" << imageName << "'" << endl;
        cout << "[OpenCV] Applying GaussianBlur(kernel_size=5x5)..." << endl;
        cout << "[OpenCV] Blur applied successfully." << endl;
    }

    void compressImage(string imageName) override {
        cout << "[OpenCV] Encoding image to JPEG format with quality=75%..." << endl;
    }
};

// ৩. Concrete Implementation using Photoshop Engine (Proprietary)
class PhotoshopEngine : public IImageProcessor {
public:
    void applyBlur(string imageName) override {
        cout << "[Photoshop Engine] Opening file '" << imageName << "' as PSD..." << endl;
        cout << "[Photoshop Engine] Applying Smart Lens Blur filter using GPU acceleration..." << endl;
        cout << "[Photoshop Engine] Rendering complete." << endl;
    }

    void compressImage(string imageName) override {
        cout << "[Photoshop Engine] Exporting for Web (PNG-8) with Lossy Compression..." << endl;
    }
};

// ক্লায়েন্ট ফাংশন (Image Editor App)
void exportProfilePicture(IImageProcessor* engine, string filename) {
    cout << "\n--- Processing Profile Picture ---" << endl;
    
    // ক্লায়েন্ট জানে না আন্ডারলাইং ইঞ্জিন কীভাবে কাজ করছে
    engine->applyBlur(filename);
    engine->compressImage(filename);
    
    cout << "--- Export Complete ---" << endl;
}

int main() {
    cout << "--- Abstract Image Processing Engine ---" << endl;

    // যদি ইউজার ফ্রি ভার্সন ব্যবহার করে, তবে OpenCV প্রসেসর কাজ করবে
    cout << "\n[Mode: Free Version]" << endl;
    IImageProcessor* freeEngine = new OpenCVProcessor();
    exportProfilePicture(freeEngine, "avatar.jpg");

    // যদি ইউজার প্রো (Pro) ভার্সন ব্যবহার করে, তবে হাই-কোয়ালিটি ফটোশপ ইঞ্জিন কাজ করবে
    cout << "\n[Mode: Premium Version]" << endl;
    IImageProcessor* proEngine = new PhotoshopEngine();
    exportProfilePicture(proEngine, "avatar.jpg");

    delete freeEngine;
    delete proEngine;

    return 0;
}
























/**
 * Topic: Abstract Image Processor (Graphics Rendering Abstraction)
 * File: 14_Abstract_Image_Processor.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো ইমেজ এডিটিং অ্যাপ বা ফিল্টার সিস্টেমে ইমেজের ওপর ম্যাথমেটিক্যাল অপারেশন 
 * (যেমন ব্লার করা, ব্রাইটনেস বাড়ানো) করতে হয়। এই কাজগুলো বিভিন্ন ইঞ্জিন (যেমন OpenCV 
 * বা Adobe Photoshop Engine) দিয়ে করা যায়। 
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IImageProcessor`: ইমেজ প্রসেস করার জন্য একটি সাধারণ ইন্টারফেস।
 * ২. Derived Classes (`OpenCVProcessor`, `PhotoshopEngine`): এরা ইন্টারফেসটিকে 
 *    ইনহেরিট করে নিজস্ব কমপ্লেক্স গ্রাফিক্স রেন্ডারিং লজিক হাইড করে রাখে।
 */