#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Database Interface
class IDatabase {
public:
    virtual void connect(string connectionString) = 0;
    virtual void insertData(string table, string data) = 0;
    virtual void queryData(string query) = 0;
    virtual void disconnect() = 0;
    virtual ~IDatabase() {}
};

// ২. Concrete Implementation for SQL DB
class MySQLDatabase : public IDatabase {
public:
    void connect(string connectionString) override {
        cout << "[MySQL] Connecting via TCP/IP to: " << connectionString << endl;
    }

    void insertData(string table, string data) override {
        cout << "[MySQL] Executing: INSERT INTO " << table << " VALUES (" << data << ");" << endl;
    }

    void queryData(string query) override {
        cout << "[MySQL] Fetching rows matching: " << query << endl;
    }

    void disconnect() override {
        cout << "[MySQL] Closing TCP/IP socket connection." << endl;
    }
};

// ৩. Concrete Implementation for NoSQL DB
class MongoDatabase : public IDatabase {
public:
    void connect(string connectionString) override {
        cout << "[MongoDB] Establishing cluster connection to: " << connectionString << endl;
    }

    void insertData(string collection, string data) override {
        cout << "[MongoDB] Executing: db." << collection << ".insertOne({" << data << "});" << endl;
    }

    void queryData(string query) override {
        cout << "[MongoDB] Fetching documents matching: " << query << endl;
    }

    void disconnect() override {
        cout << "[MongoDB] Closing cluster connection pool." << endl;
    }
};

// ক্লায়েন্ট ফাংশন যা ডেটাবেজ চেনে না, শুধু ইন্টারফেস চেনে
void performBusinessLogic(IDatabase* db, string url) {
    cout << "\n--- Application Workflow Started ---" << endl;
    db->connect(url);
    db->insertData("Users", "'Siam', 25");
    db->queryData("SELECT/FIND User Siam");
    db->disconnect();
}

int main() {
    cout << "--- Abstract Database Connector System ---" << endl;

    // MySQL ব্যবহার করে রান করানো
    IDatabase* sqlDB = new MySQLDatabase();
    performBusinessLogic(sqlDB, "jdbc:mysql://localhost:3306/appdb");
    
    // MongoDB তে শিফট করা (অ্যাপ্লিকেশন লজিক পরিবর্তন ছাড়াই!)
    IDatabase* noSqlDB = new MongoDatabase();
    performBusinessLogic(noSqlDB, "mongodb://localhost:27017/appdb");

    delete sqlDB;
    delete noSqlDB;

    return 0;
}





















/**
 * Topic: Abstract Database System (Real-World Abstraction)
 * File: 04_Abstract_Database.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো প্রফেশনাল সফটওয়্যারে ডেটাবেজ কানেক্টিভিটি অ্যাবস্ট্রাক্ট রাখা হয়, যাতে ভবিষ্যতে 
 * MySQL থেকে MongoDB তে শিফট করলে মেইন লজিক (Business Logic) এ কোনো চেঞ্জ করতে না হয়।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IDatabase`: একটি সাধারণ অ্যাবস্ট্রাক্ট ইন্টারফেস (CRUD Operations)।
 * ২. Derived Classes (`MySQLDatabase`, `MongoDatabase`): এরা ডেটাবেজের নিজস্ব কুয়েরি 
 *    ল্যাঙ্গুয়েজ ও কানেকশন লজিক ইমপ্লিমেন্ট করবে। 
 * ৩. অ্যাপ্লিকেশন শুধু `IDatabase` এর মেথডগুলো কল করবে।
 */