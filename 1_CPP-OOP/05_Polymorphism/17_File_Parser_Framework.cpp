#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ১. Abstract Base Class
class FileParser {
public:
    virtual void parse(string filePath) = 0;
    virtual ~FileParser() {}
};

// ২. Concrete CSV Parser
class CSVParser : public FileParser {
public:
    void parse(string filePath) override {
        cout << "[CSVParser] Parsing CSV file: " << filePath << endl;
        cout << "  - Splitting rows by commas (,)" << endl;
        cout << "  - Status: Data parsed successfully!" << endl;
    }
};

// ৩. Concrete JSON Parser
class JSONParser : public FileParser {
public:
    void parse(string filePath) override {
        cout << "[JSONParser] Parsing JSON file: " << filePath << endl;
        cout << "  - Decoding key-value pairs (curly braces {})" << endl;
        cout << "  - Status: JSON Object constructed successfully!" << endl;
    }
};

// রান-টাইম ফ্যাক্টরি ডিসপ্যাচার (Dynamic Selection)
FileParser* getParserForFile(string filePath) {
    if (filePath.length() > 4 && filePath.substr(filePath.length() - 4) == ".csv") {
        return new CSVParser();
    } else if (filePath.length() > 5 && filePath.substr(filePath.length() - 5) == ".json") {
        return new JSONParser();
    }
    return nullptr;
}

int main() {
    cout << "--- File Parser Ingestion System ---" << endl;

    vector<string> filesToIngest = {"users.csv", "config.json", "data.csv"};

    for (string file : filesToIngest) {
        cout << "\nIngesting: " << file << endl;
        
        // রান-টাইমে সঠিক পার্সার অবজেক্ট নেওয়া
        FileParser* parser = getParserForFile(file);

        if (parser != nullptr) {
            parser->parse(file); // Dynamic Dispatch!
            delete parser;       // মেমরি ক্লিন
        } else {
            cout << "[Error] No compatible parser found for " << file << endl;
        }
    }

    return 0;
}



























/**
 * Topic: Polymorphic File Parser Framework (System Architecture Pattern)
 * File: 17_File_Parser_Framework.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো ডাটা ইনজেকশন (Data Ingestion) বা অ্যানালিটিক্স পাইপলাইনে বিভিন্ন ফরম্যাটের ফাইল (CSV, JSON, XML) 
 * পার্স করার প্রয়োজন হয়। এ ধরনের আর্কিটেকচারে পলিমরফিজম ব্যবহার করা হয়।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `FileParser`: ফাইল রিড ও ডেটা এক্সট্রাক্ট করার একটি স্ট্যান্ডার্ড ইন্টারফেস ডিফাইন করে।
 * ২. `CSVParser` ও `JSONParser`: নিজ নিজ এক্সটেনশনের ফাইল পার্স করার জন্য অ্যালগরিদম ও মেথড ওভাররাইড করে।
 * ৩. Runtime Parser Factory: ফাইলের এক্সটেনশন দেখে রান-টাইমে সঠিক পার্সার অবজেক্ট সিলেক্ট করবে।
 */