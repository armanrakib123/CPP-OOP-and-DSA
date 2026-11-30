#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Storage Interface
class IStorageEngine {
public:
    virtual void writeData(string identifier, string data) = 0;
    virtual string readData(string identifier) = 0;
    virtual ~IStorageEngine() {}
};

// ২. Concrete Implementation for Block Storage
class BlockStorage : public IStorageEngine {
public:
    void writeData(string blockId, string data) override {
        cout << "[Block Storage] Splitting data into fixed-size blocks..." << endl;
        cout << "[Block Storage] Writing blocks to raw disk volume at Sector: " << blockId << endl;
    }

    string readData(string blockId) override {
        cout << "[Block Storage] Reading raw blocks from Sector: " << blockId << endl;
        cout << "[Block Storage] Assembling blocks into data stream..." << endl;
        return "Assembled Block Data";
    }
};

// ৩. Concrete Implementation for Object Storage
class ObjectStorage : public IStorageEngine {
public:
    void writeData(string objectKey, string data) override {
        cout << "[Object Storage] Generating Metadata for Object Key: " << objectKey << endl;
        cout << "[Object Storage] Uploading data over HTTP to Cloud Bucket..." << endl;
    }

    string readData(string objectKey) override {
        cout << "[Object Storage] Fetching Object and Metadata for Key: " << objectKey << endl;
        return "Decoded Object Data";
    }
};

// ক্লায়েন্ট অ্যাপ্লিকেশন
void backupDatabase(IStorageEngine* storage) {
    cout << "\n--- Starting Database Backup ---" << endl;
    
    // অ্যাপ্লিকেশন জানে না ডেটা কীভাবে সেভ হচ্ছে (Block না Object)। এটিই Abstraction!
    storage->writeData("backup_2024", "Database_Dump_Binary_Data...");
    
    cout << "Backup Finished Successfully." << endl;
}

int main() {
    cout << "--- Abstract Storage System ---" << endl;

    // Block Storage (যাতে ফাস্ট I/O দরকার হয়)
    cout << "\n--- Deploying on Block Storage (EBS) ---" << endl;
    IStorageEngine* ebs = new BlockStorage();
    backupDatabase(ebs);

    // Object Storage (যাতে প্রচুর ফাইল সস্তায় রাখতে হয়)
    cout << "\n--- Deploying on Object Storage (S3) ---" << endl;
    IStorageEngine* s3 = new ObjectStorage();
    backupDatabase(s3);

    delete ebs;
    delete s3;

    return 0;
}




























/**
 * Topic: Abstract Storage Engine (Block Storage vs Object Storage)
 * File: 12_Abstract_Storage.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * ক্লাউড কম্পিউটিংয়ে স্টোরেজ দুই ধরনের হয়: Block Storage (যেমন AWS EBS, যা হার্ডড্রাইভের মতো কাজ করে) 
 * এবং Object Storage (যেমন AWS S3, যা ফাইলগুলোকে অবজেক্ট হিসেবে রাখে)।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IStorageEngine`: ক্লায়েন্ট অ্যাপ্লিকেশনকে ডেটা রিড/রাইট করার একটি 
 *    অ্যাবস্ট্রাক্ট ইন্টারফেস দেয়।
 * ২. Derived Classes (`BlockStorage`, `ObjectStorage`): এরা আন্ডারলাইং হার্ডওয়্যার বা 
 *    API লেভেলের ডেটা স্টোর করার কমপ্লেক্সিটি (Complexity) হাইড করে রাখে।
 */