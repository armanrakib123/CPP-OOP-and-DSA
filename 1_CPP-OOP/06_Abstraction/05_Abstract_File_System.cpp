#include <iostream>
#include <string>

using namespace std;

// ১. Abstract File System Interface
class IFileSystem {
public:
    virtual void saveFile(string filename, string data) = 0;
    virtual string readFile(string filename) = 0;
    virtual ~IFileSystem() {}
};

// ২. Concrete Implementation for Local Storage
class LocalFileSystem : public IFileSystem {
public:
    void saveFile(string filename, string data) override {
        cout << "[Local OS] Opening file stream..." << endl;
        cout << "[Local OS] Writing bytes to C:\\App\\Storage\\" << filename << endl;
    }

    string readFile(string filename) override {
        cout << "[Local OS] Reading bytes from C:\\App\\Storage\\" << filename << endl;
        return "Dummy Data from Local Disk";
    }
};

// ৩. Concrete Implementation for AWS S3 Cloud Storage
class S3CloudFileSystem : public IFileSystem {
private:
    string bucketName;

public:
    S3CloudFileSystem(string bucket) : bucketName(bucket) {}

    void saveFile(string filename, string data) override {
        cout << "[AWS S3] Initiating HTTPS secure connection..." << endl;
        cout << "[AWS S3] Uploading object '" << filename << "' to bucket '" << bucketName << "'..." << endl;
    }

    string readFile(string filename) override {
        cout << "[AWS S3] Fetching object '" << filename << "' from bucket '" << bucketName << "'..." << endl;
        return "Dummy Data from AWS Cloud";
    }
};

// ক্লায়েন্ট অ্যাপ্লিকেশন
void uploadUserAvatar(IFileSystem* fs, string username) {
    cout << "\n--- Uploading Avatar for " << username << " ---" << endl;
    string filename = username + "_avatar.png";
    string imgData = "binary_png_data...";
    
    fs->saveFile(filename, imgData);
    cout << "Upload Complete!" << endl;
}

int main() {
    cout << "--- Abstract File Storage System ---" << endl;

    // টেস্টিংয়ের সময় লোকাল ফাইল সিস্টেম ব্যবহার
    IFileSystem* localFS = new LocalFileSystem();
    uploadUserAvatar(localFS, "siam");

    // প্রোডাকশনে ক্লাউড স্টোরেজ ব্যবহার
    IFileSystem* cloudFS = new S3CloudFileSystem("faang-media-bucket");
    uploadUserAvatar(cloudFS, "karim");

    delete localFS;
    delete cloudFS;

    return 0;
}























/**
 * Topic: Abstract File System (Local vs Cloud Storage)
 * File: 05_Abstract_File_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * মডার্ন অ্যাপ্লিকেশনগুলোতে ফাইল সেভ করার জায়গা (যেমন Local Hard Drive বা AWS S3 Cloud) পরিবর্তনশীল 
 * হতে পারে। এই জটিলতা এড়াতে অ্যাবস্ট্রাকশন ব্যবহার করে ফাইলের রিড-রাইট অপারেশনগুলো ডিফাইন করা হয়।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IFileSystem`: ফাইল সেভ এবং রিড করার স্ট্যান্ডার্ড ইন্টারফেস।
 * ২. Derived Classes (`LocalFileSystem`, `S3CloudFileSystem`): লোকাল ড্রাইভ এবং ক্লাউড এপিআইয়ের 
 *    নির্ভুল ও জটিল ব্যাকএন্ড লজিক ইমপ্লিমেন্ট করবে।
 */