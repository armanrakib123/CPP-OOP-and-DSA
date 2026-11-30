#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

// ১. Abstract Interface (ক্লায়েন্টের জন্য)
class ISpreadsheet {
public:
    virtual void set(int row, char column, int val) = 0;
    virtual int get(int row, char column) = 0;
    virtual int sum(int row, char column, vector<string> numbers) = 0;
    virtual ~ISpreadsheet() {}
};

// ২. Concrete Spreadsheet Engine
class ExcelEngine : public ISpreadsheet {
private:
    // সেলের ভ্যালু রাখার জন্য 2D গ্রিড
    vector<vector<int>> grid;
    
    // কোন সেলে কী ফর্মুলা আছে তা মনে রাখার জন্য ম্যাপ (যেমন: "A1" -> {"B2", "C3:D4"})
    unordered_map<string, vector<string>> formulas;

    // স্ট্রিং পার্স করে (যেমন "A1" বা "A1:B2") সেলের টোটাল যোগফল বের করার হিডেন রিকার্সিভ লজিক
    int calculateFormula(string cellId) {
        if (formulas.find(cellId) == formulas.end()) {
            // যদি ফর্মুলা না থাকে, তবে গ্রিডের ডিরেক্ট ভ্যালু রিটার্ন করবে
            int r = stoi(cellId.substr(1)) - 1;
            int c = cellId[0] - 'A';
            return grid[r][c];
        }

        int totalSum = 0;
        // যদি ফর্মুলা থাকে, তবে ফর্মুলার প্রতিটা আইটেম রিকার্সিভভাবে যোগ করবে
        for (string item : formulas[cellId]) {
            if (item.find(':') != string::npos) {
                // Range (e.g. A1:B2)
                int pos = item.find(':');
                string start = item.substr(0, pos);
                string end = item.substr(pos + 1);

                int startRow = stoi(start.substr(1)) - 1;
                int startCol = start[0] - 'A';
                int endRow = stoi(end.substr(1)) - 1;
                int endCol = end[0] - 'A';

                for (int r = startRow; r <= endRow; r++) {
                    for (int c = startCol; c <= endCol; c++) {
                        string subCell = string(1, c + 'A') + to_string(r + 1);
                        totalSum += calculateFormula(subCell); // রিকার্সন
                    }
                }
            } else {
                // Single Cell (e.g. A1)
                totalSum += calculateFormula(item); // রিকার্সন
            }
        }
        return totalSum;
    }

public:
    ExcelEngine(int height, char width) {
        grid.assign(height, vector<int>(width - 'A' + 1, 0));
    }

    void set(int row, char column, int val) override {
        // সেলে নতুন ভ্যালু বসালে আগের ফর্মুলা মুছে যায়
        string cellId = string(1, column) + to_string(row);
        formulas.erase(cellId);
        grid[row - 1][column - 'A'] = val;
        cout << "[Engine] Set " << cellId << " = " << val << endl;
    }

    int get(int row, char column) override {
        string cellId = string(1, column) + to_string(row);
        // অ্যাবস্ট্রাক্ট হিডেন মেথড কল করে রেজাল্ট নিয়ে আসা
        return calculateFormula(cellId); 
    }

    int sum(int row, char column, vector<string> numbers) override {
        string cellId = string(1, column) + to_string(row);
        formulas[cellId] = numbers;
        cout << "[Engine] Assigned Formula to " << cellId << endl;
        return calculateFormula(cellId);
    }
};

int main() {
    cout << "--- Abstract Excel Spreadsheet Engine ---" << endl;

    // ক্লায়েন্ট শুধু ইন্টারফেসের সাথে কথা বলবে (3x3 গ্রিড)
    ISpreadsheet* excel = new ExcelEngine(3, 'C');

    excel->set(1, 'A', 2); // A1 = 2
    excel->sum(3, 'C', {"A1", "A1:B2"}); // C3 = A1 + (A1+A2+B1+B2) 
    
    // A2, B1, B2 যেহেতু 0, তাই C3 = 2 + (2+0+0+0) = 4 হওয়া উচিত
    cout << "Value of C3: " << excel->get(3, 'C') << " (Expected: 4)" << endl;

    // A1 এর মান চেঞ্জ করে 4 করলাম। এখন C3 রিকার্সিভলি আপডেট হওয়া উচিত।
    excel->set(1, 'A', 4); // A1 = 4
    
    // C3 = 4 + (4+0+0+0) = 8 হওয়া উচিত
    cout << "Value of C3 after A1 update: " << excel->get(3, 'C') << " (Expected: 8)" << endl;

    delete excel;
    return 0;
}


























/**
 * Topic: System Design - LeetCode 631 (Design Excel Sum Formula) using Abstraction
 * File: 22_Design_Excel_Spreadsheet.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 631 প্রবলেম। একটি এক্সেল স্প্রেডশিটে যখন কোনো সেলে ফর্মুলা (যেমন A1+B2) 
 * সেট করা হয়, তখন অন্য কোনো সেলের ভ্যালু চেঞ্জ হলে ফর্মুলার রেজাল্টও আপডেট হতে হয়। 
 * এর পেছনে একটি জটিল ডিপেনডেন্সি গ্রাফ (Dependency Graph) কাজ করে। 
 * আমরা এই জটিল গ্রাফটিকে একটি অ্যাবস্ট্রাক্ট ইন্টারফেসের আড়ালে লুকিয়ে রাখব।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `ISpreadsheet`: ইউজার শুধু এই ইন্টারফেসের `set()`, `get()`, `sum()` ব্যবহার করবে।
 * ২. Derived Class `ExcelEngine`: এটি ভেতরে রিকার্সিভ (Recursive) গ্রাফ ট্রাভার্সাল করে 
 *    ফর্মুলা ক্যালকুলেশন করবে, যা ইউজারের কাছে পুরোপুরি অ্যাবস্ট্রাক্ট থাকবে।
 */