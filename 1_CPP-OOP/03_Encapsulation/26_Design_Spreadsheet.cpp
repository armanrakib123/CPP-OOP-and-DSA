#include <iostream>
#include <vector>

using namespace std;

class Spreadsheet {
private:
    vector<vector<int>> grid;
    int rows;
    int cols;

    // প্রাইভেট হেল্পার: ইনডেক্স রেঞ্জের ভেতরে আছে কিনা চেক করা
    bool isValid(int r, int c) const {
        return (r >= 0 && r < rows && c >= 0 && c < cols);
    }

public:
    Spreadsheet(int r, int c) {
        rows = r;
        cols = c;
        // র এবং কলাম অনুযায়ী 2D ভেক্টর জিরো দিয়ে ইনিশিয়ালাইজ করা
        grid.assign(rows, vector<int>(cols, 0));
        cout << "[System] Spreadsheet created: " << rows << "x" << cols << endl;
    }

    // সেল এর মান সেট করা (Validation সহ)
    void setCell(int r, int c, int val) {
        if (isValid(r, c)) {
            grid[r][c] = val;
            cout << "Cell (" << r << "," << c << ") updated to " << val << endl;
        } else {
            cout << "[Error] Out of bounds! Cannot set cell (" << r << "," << c << ")" << endl;
        }
    }

    // সেল এর মান পড়া (Validation সহ)
    int getCell(int r, int c) const {
        if (isValid(r, c)) {
            return grid[r][c];
        }
        cout << "[Error] Out of bounds! Returning -1." << endl;
        return -1;
    }

    // একটি নির্দিষ্ট সারির (Row) সব মান যোগ করা
    int sumRow(int r) const {
        if (r < 0 || r >= rows) {
            cout << "[Error] Invalid row index!" << endl;
            return -1;
        }
        int total = 0;
        for (int c = 0; c < cols; c++) {
            total += grid[r][c];
        }
        return total;
    }
};

int main() {
    Spreadsheet sheet(3, 3); // ৩x৩ স্প্রেডশিট

    // ১. ভ্যালিড সেল আপডেট
    cout << "\nUpdating valid cells..." << endl;
    sheet.setCell(0, 0, 10);
    sheet.setCell(0, 1, 20);
    sheet.setCell(0, 2, 30);

    // ২. ইনভ্যালিড সেল আপডেট করার চেষ্টা
    cout << "\nAttempting invalid update..." << endl;
    sheet.setCell(5, 5, 100); // এটি ক্র্যাশ করবে না, শুধু Error দেখাবে

    // ৩. সেল পড়া
    cout << "\nValue at (0, 1): " << sheet.getCell(0, 1) << endl;
    
    // ৪. রো (Row) এর সামেশন বের করা
    cout << "Sum of Row 0: " << sheet.sumRow(0) << " (Expected: 60)" << endl;

    return 0;
}




























/**
 * Topic: System Design - Spreadsheet Encapsulation
 * File: 26_Design_Spreadsheet.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এই ফাইলে আমরা একটি স্প্রেডশিট (যেমন MS Excel বা Google Sheets) ডিজাইন করব।
 * 
 * রুলস ও এনক্যাপসুলেশন লজিক:
 * ১. স্প্রেডশিটের ডেটা একটি 2D Matrix বা `vector<vector<int>>` তে সেভ থাকবে যা সম্পূর্ণ প্রাইভেট।
 * ২. বাইরে থেকে কেউ সরাসরি ইনডেক্স ব্যবহার করে (যেমন `grid[10][20] = 5`) ডেটা সেট করতে পারবে না। 
 *    কারণ ইনডেক্স ভুল হলে প্রোগ্রাম ক্র্যাশ (Segmentation Fault) করতে পারে।
 * ৩. এর বদলে `setCell(r, c, val)` এবং `getCell(r, c)` মেথড দেওয়া হবে, যা আগে ইনডেক্স ভ্যালিড (Valid) 
 *    কিনা তা চেক করবে। 
 * ৪. এছাড়া কলাম বা সারির যোগফল বের করার জন্য স্পেশাল ফাংশন থাকবে।
 */