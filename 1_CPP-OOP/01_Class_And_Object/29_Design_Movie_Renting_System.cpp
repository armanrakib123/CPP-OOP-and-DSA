#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <tuple>

using namespace std;

class MovieRentingSystem {
private:
    // {shop, movie} -> price ম্যাপিং
    map<pair<int, int>, int> priceMap;

    // movie -> set of {price, shop} (দোকানে মজুদ থাকা অবিক্রীত মুভি)
    map<int, set<pair<int, int>>> unrented;

    // set of {price, shop, movie} (রেন্ট করা বা গ্রাহকদের কাছে থাকা মুভি)
    set<tuple<int, int, int>> rented;

public:
    MovieRentingSystem(int n, vector<vector<int>>& entries) {
        for (const auto &entry : entries) {
            int shop = entry[0];
            int movie = entry[1];
            int price = entry[2];
            
            priceMap[{shop, movie}] = price;
            unrented[movie].insert({price, shop});
        }
    }

    // মুভি সার্চ: ৫টি সবচেয়ে সস্তা শপের আইডি রিটার্ন করে
    vector<int> search(int movie) {
        vector<int> result;
        int count = 0;
        // যদি মুভিটি সিস্টেমে থাকে
        if (unrented.find(movie) != unrented.end()) {
            for (const auto &pair : unrented[movie]) {
                if (count >= 5) break;
                result.push_back(pair.second); // shop ID যোগ
                count++;
            }
        }
        return result;
    }

    // মুভি রেন্ট করা
    void rent(int shop, int movie) {
        int price = priceMap[{shop, movie}];
        
        // ১. আন-রেন্টেড সেট থেকে বাদ দেব
        unrented[movie].erase({price, shop});
        
        // ২. রেন্টেড সেটে যুক্ত করব
        rented.insert({price, shop, movie});
    }

    // মুভি ফেরত দেওয়া
    void drop(int shop, int movie) {
        int price = priceMap[{shop, movie}];
        
        // ১. রেন্টেড সেট থেকে বাদ দেব
        rented.erase({price, shop, movie});
        
        // ২. আন-রেন্টেড সেটে ফেরত পাঠাব
        unrented[movie].insert({price, shop});
    }

    // ধার করা সস্তা মুভিগুলোর রিপোর্ট
    vector<vector<int>> report() {
        vector<vector<int>> result;
        int count = 0;
        for (const auto &tup : rented) {
            if (count >= 5) break;
            int shop = get<1>(tup);
            int movie = get<2>(tup);
            result.push_back({shop, movie});
            count++;
        }
        return result;
    }
};

int main() {
    // দোকান, মুভি, দাম এন্ট্রি সমূহ: 
    // Shop 0: Movie 1 ($3), Movie 2 ($8)
    // Shop 1: Movie 1 ($2), Movie 3 ($5)
    // Shop 2: Movie 2 ($6)
    vector<vector<int>> entries = {
        {0, 1, 3}, {0, 2, 8}, {1, 1, 2}, {1, 3, 5}, {2, 2, 6}
    };

    MovieRentingSystem system(3, entries);

    // ১. মুভি ১ সার্চ করছি (শপ ১-এ দাম ২, শপ ০-এ দাম ৩)
    cout << "Search Movie 1 cheapest shops: ";
    auto shops = system.search(1);
    for (int shop : shops) cout << shop << " "; // Expected: 1 0
    cout << endl;

    // ২. শপ ১ থেকে মুভি ১ রেন্ট নিচ্ছি
    cout << "\nRenting Movie 1 from Shop 1..." << endl;
    system.rent(1, 1);

    // ৩. রেন্ট করার পর মুভি ১ সার্চ করছি (শপ ১ রেন্ট হয়ে গেছে, তাই শুধু শপ ০ দেখাবে)
    cout << "Search Movie 1 after renting: ";
    shops = system.search(1);
    for (int shop : shops) cout << shop << " "; // Expected: 0
    cout << endl;

    // ৪. শপ ২ থেকে মুভি ২ রেন্ট নিচ্ছি
    cout << "Renting Movie 2 from Shop 2..." << endl;
    system.rent(2, 2);

    // ৫. বর্তমানে রেন্ট করা মুভিগুলোর সস্তা ৫টির রিপোর্ট জেনারেট করছি
    cout << "\nReport of rented movies [shop, movie]:" << endl;
    auto rep = system.report();
    for (const auto &v : rep) {
        cout << "[Shop: " << v[0] << ", Movie: " << v[1] << "] | ";
    }
    // Expected: [Shop 1, Movie 1] (price $2), [Shop 2, Movie 2] (price $6)
    cout << endl;

    // ৬. মুভি ফেরত দিয়ে চেক করা
    cout << "\nReturning Movie 1 to Shop 1..." << endl;
    system.drop(1, 1);
    
    cout << "Report of rented movies after dropping Movie 1:" << endl;
    rep = system.report();
    for (const auto &v : rep) {
        cout << "[Shop: " << v[0] << ", Movie: " << v[1] << "] | ";
    } // Expected only [Shop 2, Movie 2]
    cout << endl;

    return 0;
}




























/**
 * Topic: Class Design - LeetCode 1912 (Design Movie Renting System)
 * File: 29_Design_Movie_Renting_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1912 (Design Movie Renting System) প্রবলেম। 
 * এটি একটি উচ্চ মানের সিস্টেম ডিজাইন প্রবলেম যা FAANG (বিশেষ করে Amazon, Netflix) ইন্টারভিউতে খুবই জনপ্রিয়।
 * 
 * রুলস ও মেথডস:
 * ১. `MovieRentingSystem(n, entries)`: মুভি সিস্টেম ইনিশিয়ালাইজ করে। entries এর প্রতিটি উপাদান হলো [shop, movie, price]।
 * ২. `search(movie)`: এই মুভিটি এখনও রেন্ট বা ধার দেওয়া হয়নি এমন ৫টি সবচেয়ে সস্তা শপের লিস্ট রিটার্ন করবে (সর্টিং রুল: কম দাম আগে, সমান দাম হলে কম শপ আইডি আগে)।
 * ৩. `rent(shop, movie)`: নির্দিষ্ট দোকান থেকে মুভিটি রেন্ট বা বুক করা হবে।
 * ৪. `drop(shop, movie)`: রেন্ট করা মুভি ফেরত দেওয়া হবে।
 * ৫. `report()`: বর্তমানে রেন্ট বা ধার নেওয়া রয়েছে এমন ৫টি সবচেয়ে সস্তা মুভির ডিটেইলস [shop, movie] পেয়ার লিস্ট রিটার্ন করবে।
 * 
 * অপ্টিমাইজড ডেটা স্ট্রাকচার (Data Structure choices):
 * - `priceMap`: {shop, movie} -> price (মুভির দাম কত তা দ্রুত ওয়ান-টু-ওয়ান খুঁজতে std::map ব্যবহার করা হয়েছে)।
 * - `unrented`: movie -> set<pair<price, shop>> (একটি মুভি কোন কোন শপে কত দামে আছে তা সর্টেড রাখার জন্য)।
 * - `rented`: set<tuple<price, shop, movie>> (ধার নেওয়া সব মুভির দাম, শপ ও মুভি আইডি অনুযায়ী সর্টেড রাখার জন্য, যাতে report() মেথডে O(1) এ অ্যাক্সেস পাওয়া যায়)।
 */