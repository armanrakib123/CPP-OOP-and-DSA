#include <iostream>
#include <string>
using namespace std;

class DocumentProcessor {
public:
    // পিওর ভার্চুয়াল মেথড (চুক্তি: যে এই ক্লাসটি ইনহেরিট করবে তাকে এই ৩টি মেথড বানাতেই হবে)
    virtual void openFile(string filename) = 0;
    virtual void processContent() = 0;
    virtual void saveAndClose() = 0;

    // একটি সাধারণ মেথড যা এই চুক্তির ওপর ভিত্তি করে কাজ করে (Template Method Pattern)
    void executeWorkflow(string filename) {
        openFile(filename);
        processContent();
        saveAndClose();
    }
    
    virtual ~DocumentProcessor() {}
};

// ২. Concrete Class (চুক্তি মেনে ৩টি মেথডই ইমপ্লিমেন্ট করেছে)
class WordProcessor : public DocumentProcessor {
public:
    void openFile(string filename) override {
        cout << "[Word] Opening .docx file: " << filename << endl;
    }

    void processContent() override {
        cout << "[Word] Formatting text, checking grammar..." << endl;
    }

    void saveAndClose() override {
        cout << "[Word] Saving changes and closing document." << endl << endl;
    }
};

// ৩. Incomplete Concrete Class (একটি মেথড ইমপ্লিমেন্ট করেনি)
class PDFViewer : public DocumentProcessor {
public:
    void openFile(string filename) override {
        cout << "[PDF] Opening .pdf file: " << filename << endl;
    }

    void processContent() override {
        cout << "[PDF] Rendering pages..." << endl;
    }

    // saveAndClose() ওভাররাইড করা হয়নি!
    // এর ফলে PDFViewer ক্লাসটিও একটি Abstract Class হিসেবেই থেকে যাবে।
};

int main() {
    cout << "--- Pure Virtual Methods & Contracts ---" << endl;

    DocumentProcessor* doc1 = new WordProcessor();
    doc1->executeWorkflow("Resume.docx");

    delete doc1;
    return 0;
}
























/**
 * Topic: Pure Virtual Method (Contract Enforcement)
 * File: 02_Pure_Virtual_Method.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * Pure Virtual Method একটি ক্লাসে থাকলে সেই ক্লাসটি অ্যাবস্ট্রাক্ট হয়ে যায়। 
 * এর সবচেয়ে বড় সুবিধা হলো "Contract Enforcement" বা চুক্তি নিশ্চিত করা।
 * 
 * রুলস:
 * - প্যারেন্ট ক্লাসে যদি কোনো পিওর ভার্চুয়াল মেথড থাকে, তবে চাইল্ড ক্লাসকে অবশ্যই সেটি 
 *   ওভাররাইড (ইমপ্লিমেন্ট) করতে হবে।
 * - যদি চাইল্ড ক্লাস ওভাররাইড না করে, তবে কম্পাইলার এরর থ্রো করবে অথবা চাইল্ড ক্লাসটিও 
 *   অ্যাবস্ট্রাক্ট ক্লাস হিসেবে গণ্য হবে, যার কোনো অবজেক্ট তৈরি করা যাবে না।
 */