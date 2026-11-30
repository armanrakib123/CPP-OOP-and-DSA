#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>

using namespace std;

class SQL {
private:
    struct Table {
        int nextId;
        int numColumns;
        // rowId -> row (list of values)
        unordered_map<int, vector<string>> rows;

        Table() : nextId(1), numColumns(0) {}
        Table(int cols) : nextId(1), numColumns(cols) {}
    };

    // Table Name -> Table Object
    unordered_map<string, Table> database;

public:
    // কনস্ট্রাক্টর: স্কিমা দিয়ে ডেটাবেস তৈরি করে
    SQL(vector<string> names, vector<int> columns) {
        for (size_t i = 0; i < names.size(); i++) {
            database[names[i]] = Table(columns[i]);
        }
        cout << "[SQL Database] Schema initialized with " << names.size() << " tables." << endl;
    }

    // টেবিলটিতে নতুন রেকর্ড ইনসার্ট করা
    void insertRow(string name, vector<string> row) {
        Table &table = database[name];
        int id = table.nextId;
        table.rows[id] = row; // রেকর্ড স্টোর
        table.nextId++;       // অটো-ইনক্রিমেন্ট
        cout << "Inserted Row into table '" << name << "' with auto-increment ID: " << id << endl;
    }

    // টেবিল থেকে নির্দিষ্ট রো মুছে ফেলা
    void deleteRow(string name, int rowId) {
        Table &table = database[name];
        table.rows.erase(rowId);
        cout << "Deleted Row ID " << rowId << " from table '" << name << "'" << endl;
    }

    // নির্দিষ্ট সেলের ভ্যালু খোঁজা (columnId is 1-based)
    string selectCell(string name, int rowId, int columnId) {
        Table &table = database[name];
        // rows ম্যাপ থেকে রো ভেক্টর বের করা
        const vector<string> &row = table.rows[rowId];
        // কলাম আইডি ১-ভিত্তিক হওয়ায় ইনডেক্সিং হবে (columnId - 1)
        return row[columnId - 1];
    }
};

int main() {
    // টেবিল স্কিমা ডিফাইন করা হচ্ছে:
    // "users" টেবিলে ৩টি কলাম
    // "products" টেবিলে ২টি কলাম
    vector<string> tables = {"users", "products"};
    vector<int> cols = {3, 2};

    SQL db(tables, cols);

    // ১. "users" টেবিলে ডেটা ইনসার্ট (ID হবে ১)
    db.insertRow("users", {"Alice", "24", "New York"});
    // ২. "users" টেবিলে ডেটা ইনসার্ট (ID হবে ২)
    db.insertRow("users", {"Bob", "30", "San Francisco"});

    // ৩. সেল সিলেক্ট করে ভেরিফাই করা
    // user ID 1 এর ২য় কলাম (Age) -> Expected: "24"
    cout << "\nSelecting Cell (users, ID 1, Column 2): " 
         << db.selectCell("users", 1, 2) << endl;

    // user ID 2 এর ৩য় কলাম (City) -> Expected: "San Francisco"
    cout << "Selecting Cell (users, ID 2, Column 3): " 
         << db.selectCell("users", 2, 3) << endl;

    // ৪. ডিলিট অপারেশন টেস্ট
    db.deleteRow("users", 1);

    return 0;
}

























/**
 * Topic: Class Design - LeetCode 2408 (Design SQL)
 * File: 28_Design_SQL.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 2408 (Design SQL) প্রবলেম।
 * এখানে আমরা একটি রিলেশনাল ডেটাবেস SQL কোয়েরি ইঞ্জিন সিমুলেশন ক্লাস ডিজাইন করব।
 * 
 * রুলস:
 * ১. কনস্ট্রাক্টর: বেশ কয়েকটি টেবিলের নাম এবং তাদের কলামের সংখ্যা নিয়ে ডেটাবেস স্কিমা ইনিশিয়ালাইজ করে।
 * ২. `insertRow(tableName, row)`: টেবিলটিতে একটি নতুন রো বা রেকর্ড যোগ করে। 
 *    প্রতিটি টেবিলের জন্য Row ID অটো-ইনক্রিমেন্ট (১ থেকে শুরু) হয়ে ইউনিক আইডেন্টিফায়ার তৈরি করে।
 * ৩. `deleteRow(tableName, rowId)`: নির্দিষ্ট টেবিল থেকে প্রদত্ত রোটি ডিলিট করে।
 * ৪. `selectCell(tableName, rowId, columnId)`: নির্দিষ্ট টেবিল, রো আইডি এবং কলাম নম্বর (১-ভিত্তিক) থেকে ভ্যালুটি রিটার্ন করে।
 * 
 * অপ্টিমাইজড ডেটা আর্কিটেকচার:
 * - আমরা একটি ইনার স্ট্রাকচার `Table` ডিফাইন করব যাতে `nextId` কাউন্টার এবং `unordered_map<int, vector<string>> rows` থাকবে।
 * - মেইন ক্লাসে `unordered_map<string, Table> database` ব্যবহার করে সব টেবিল ম্যাপে রাখব।
 */