#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

class Excel {
private:
    vector<vector<int>> grid;
    // Cell ID -> List of dependent Cell IDs (e.g., "C2" -> ["A1", "B1"])
    unordered_map<string, vector<string>> formulas;

    // স্থানাঙ্ক (Row, Col) কে স্ট্রিং আইডিতে কনভার্ট করা (যেমন 0,0 -> "A1")
    string getCellId(int r, int c) {
        char colChar = 'A' + c;
        string rowStr = to_string(r + 1);
        return string(1, colChar) + rowStr;
    }

public:
    Excel(int rows, int cols) {
        grid.assign(rows, vector<int>(cols, 0));
    }

    // সেলের ভ্যালু সরাসরি সেট করা (এবং পুরনো ফর্মুলা মুছে ফেলা)
    void set(int r, int c, int val) {
        string cellId = getCellId(r, c);
        formulas.erase(cellId); // সরাসরি মান বসালে ফর্মুলা বাতিল হয়ে যায়
        grid[r][c] = val;
    }

    // সেলের মান পড়া (যদি ফর্মুলা থাকে তবে তা ইভ্যালুয়েট করে রিটার্ন করা)
    int get(int r, int c) {
        string cellId = getCellId(r, c);
        
        // যদি সেলের কোনো ফর্মুলা থাকে
        if (formulas.count(cellId)) {
            int sum = 0;
            for (string dep : formulas[cellId]) {
                // সেল আইডি থেকে স্থানাঙ্ক বের করা (যেমন "A1" -> r=0, c=0)
                int depC = dep[0] - 'A';
                int depR = stoi(dep.substr(1)) - 1;
                
                // রিকার্সিভভাবে (Recursively) যোগফল বের করা
                sum += get(depR, depC);
            }
            return sum;
        }
        
        // ফর্মুলা না থাকলে সরাসরি ভ্যালু রিটার্ন
        return grid[r][c];
    }

    // সেলের জন্য যোগফলের ফর্মুলা সেট করা
    void sum(int r, int c, vector<string> deps) {
        string cellId = getCellId(r, c);
        formulas[cellId] = deps;
    }
};

int main() {
    Excel sheet(3, 3); // ৩x৩ স্প্রেডশিট (A1 থেকে C3)

    // ১. সাধারণ মান সেট করা
    sheet.set(0, 0, 10); // A1 = 10
    sheet.set(0, 1, 20); // B1 = 20

    // ২. C1 সেলে ফর্মুলা সেট করা (C1 = A1 + B1)
    sheet.sum(0, 2, {"A1", "B1"});

    cout << "Value of A1: " << sheet.get(0, 0) << endl;
    cout << "Value of B1: " << sheet.get(0, 1) << endl;
    
    // ৩. C1 এর মান পড়া (এটি নিজে নিজেই A1 এবং B1 এর মান যোগ করে আনবে)
    cout << "Value of C1 (Sum Formula): " << sheet.get(0, 2) << " (Expected: 30)" << endl;

    // ৪. A1 এর মান পরিবর্তন করা
    cout << "\nChanging A1 to 50..." << endl;
    sheet.set(0, 0, 50);

    // ৫. C1 এর মান আবার পড়া (এটি অটোমেটিক্যালি আপডেট হওয়া মান যোগ করবে)
    cout << "Value of C1 Now: " << sheet.get(0, 2) << " (Expected: 70)" << endl;

    return 0;
}




























/**
 * Topic: System Design - LeetCode 631 (Design Excel Sum Formula)
 * File: 29_Design_Excel_Sum_Formula.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 631 (Design Excel Sum Formula) এর একটি সিম্প্লিফায়েড লজিক।
 * আমরা স্প্রেডশিটের এমন একটি ফর্মুলা ইঞ্জিন বানাব যা অন্যান্য সেলের যোগফল (Sum) নিজের কাছে রাখতে পারে।
 * 
 * এনক্যাপসুলেশন (Data Hiding & Internal Recursion):
 * ১. `grid`: সাধারণ সেলের ভ্যালুগুলো রাখার জন্য একটি 2D Matrix।
 * ২. `formulas`: কোন সেল কোন কোন সেলের ওপর নির্ভরশীল (Dependent), তা ট্র্যাক করার জন্য একটি ম্যাপ।
 *    যেমন: `formulas["C2"] = {"A1", "B1"}` মানে হলো C2 এর মান A1 এবং B1 এর যোগফল।
 * ৩. বাইরে থেকে কেউ `get(r, c)` কল করলে, সিস্টেম নিজে চেক করবে যে এই সেলের কোনো ফর্মুলা আছে কিনা। 
 *    ফর্মুলা থাকলে সে রিকার্সিভভাবে (Recursively) ডিপেন্ডেন্ট সেলগুলোর মান যোগ করে রিটার্ন করবে।
 *    ব্যবহারকারী এই রিকার্শনের কিছুই জানতে পারবে না!
 */