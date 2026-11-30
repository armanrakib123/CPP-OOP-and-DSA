#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <sstream>

using namespace std;

// ১. Base Class: Basic Sheet Grid
class BasicSheet {
protected:
    vector<vector<int>> grid;
    int rows, cols;

public:
    BasicSheet(int r, int c) : rows(r), cols(c) {
        grid.assign(r, vector<int>(c, 0));
    }

    // সেলের বেসিক মান সেট করা
    virtual void setCell(int r, int c, int val) {
        if (r >= 0 && r < rows && c >= 0 && c < cols) {
            grid[r][c] = val;
        }
    }

    // সেলের বেসিক মান রিড করা
    virtual int getCell(int r, int c) {
        if (r >= 0 && r < rows && c >= 0 && c < cols) {
            return grid[r][c];
        }
        return 0;
    }

    virtual ~BasicSheet() {}
};

// ২. Derived Class: Excel (BasicSheet কে ইনহেরিট করছে)
class Excel : public BasicSheet {
private:
    // Cell ID -> List of dependent Cell coordinates (e.g. "C1" -> ["A1", "B1"])
    unordered_map<string, vector<string>> formulas;

    // সেল কোঅর্ডিনেট থেকে স্ট্রিং তৈরি করা (0,0 -> "A1")
    string getCellId(int r, int c) {
        char colChar = 'A' + c;
        return string(1, colChar) + to_string(r + 1);
    }

    // স্ট্রিং সেল আইডি থেকে স্থানাঙ্ক বের করা ("A1" -> r=0, c=0)
    pair<int, int> parseCellId(string s) {
        int c = s[0] - 'A';
        int r = stoi(s.substr(1)) - 1;
        return {r, c};
    }

public:
    Excel(int r, int c) : BasicSheet(r, c) {}

    // ওভাররাইড করা সেট মেথড: নতুন ভ্যালু বসালে সেই সেলের আগের সমস্ত ফর্মুলা মুছে যাবে
    void setCell(int r, int c, int val) override {
        string cellId = getCellId(r, c);
        formulas.erase(cellId);      // ফর্মুলা রিমুভ
        BasicSheet::setCell(r, c, val); // Base Class method call
    }

    // ওভাররাইড করা গেট মেথড: ফর্মুলা থাকলে রিকার্সিভলি হিসাব করে ভ্যালু আনবে
    int getCell(int r, int c) override {
        string cellId = getCellId(r, c);
        
        // যদি এই সেলের কোনো ফর্মুলা রেজিস্টার করা থাকে
        if (formulas.count(cellId)) {
            int totalSum = 0;
            for (string dep : formulas[cellId]) {
                pair<int, int> coord = parseCellId(dep);
                totalSum += getCell(coord.first, coord.second); // রিকার্সিভ কল
            }
            return totalSum;
        }

        // ফর্মুলা না থাকলে বেস ক্লাসের নরমাল রিড কল
        return BasicSheet::getCell(r, c);
    }

    // ফর্মুলা সেট করা
    void sum(int r, int c, vector<string> numbers) {
        string cellId = getCellId(r, c);
        formulas[cellId] = numbers;
    }
};

int main() {
    cout << "--- Excel Advanced Sheet Simulation ---" << endl;
    
    // ৩x৩ সাইজের এক্সেল শিট তৈরি (A1 থেকে C3)
    Excel sheet(3, 3);

    // A1 = 5, B1 = 10
    sheet.setCell(0, 0, 5);
    sheet.setCell(0, 1, 10);

    // C1 = A1 + B1
    sheet.sum(0, 2, {"A1", "B1"});

    cout << "A1: " << sheet.getCell(0, 0) << endl;
    cout << "B1: " << sheet.getCell(0, 1) << endl;
    cout << "C1 (Sum of A1 and B1): " << sheet.getCell(0, 2) << " (Expected: 15)" << endl;

    // A1 এর মান পরিবর্তন করা (C1 রিকার্সিভলি পরিবর্তিত হওয়া উচিত)
    cout << "\nUpdating A1 to 20..." << endl;
    sheet.setCell(0, 0, 20);

    cout << "C1 (Sum after A1 updated): " << sheet.getCell(0, 2) << " (Expected: 30)" << endl;

    return 0;
}





















/**
 * Topic: System Design - LeetCode 631 (Design Excel)
 * File: 30_Design_Excel.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি আমাদের সমগ্র কারিকুলামের সর্বশেষ এবং ৩০তম ফাইল! এখানে আমরা ইনহেরিটেন্স ব্যবহার করে 
 * একটি চমৎকার 'Design Excel' প্রবলেম সমাধান করব।
 * 
 * ইনহেরিটেন্স ডিজাইন:
 * ১. Base Class `BasicSheet`: সাধারণ স্প্রেডশিটের মতো শুধুমাত্র 2D ম্যাট্রিক্স মেমরি স্টোরেজ 
 *    এবং সেল আপডেট করার বেসিক মেথড (`set`, `get`) প্রদান করে।
 * ২. Derived Class `Excel : public BasicSheet`: বেস ক্লাস থেকে বেসিক গ্রিড রিইউজ করে 
 *    অতিরিক্ত সেল ডিপেন্ডেন্সি ফর্মুলা এবং ফর্মুলা ভিত্তিক ডাইনামিক যোগফল ইভ্যালুয়েশন ফিচার 
 *    (`sum` এবং ওভাররাইডেড `get`) যুক্ত করে।
 */