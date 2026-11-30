#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <map>

using namespace std;

// ১. Abstract Interface (ক্লায়েন্টের জন্য)
class IMovieRental {
public:
    virtual void addMovie(int shop, int movie, int price) = 0;
    virtual vector<int> search(int movie) = 0;
    virtual void rentMovie(int shop, int movie) = 0;
    virtual void dropMovie(int shop, int movie) = 0;
    virtual vector<vector<int>> report() = 0;
    virtual ~IMovieRental() {}
};

// ২. Concrete System Engine
class MovieRentalEngine : public IMovieRental {
private:
    // দোকান ও মুভি আইডি থেকে দাম বের করার ম্যাপ: map[shop][movie] = price
    unordered_map<int, unordered_map<int, int>> prices;
    
    // কোনো নির্দিষ্ট মুভি কোন কোন দোকানে Available আছে, তা দাম অনুযায়ী সর্ট করে রাখা
    // movie -> set<{price, shop}>
    unordered_map<int, set<pair<int, int>>> availableMovies;
    
    // বর্তমানে রেন্টে (Rent) থাকা সব মুভিগুলোকে সর্ট করে রাখা
    // set<{price, shop, movie}>
    set<vector<int>> rentedMovies;

public:
    MovieRentalEngine() {}

    void addMovie(int shop, int movie, int price) override {
        prices[shop][movie] = price;
        availableMovies[movie].insert({price, shop});
        cout << "[System] Added Movie " << movie << " at Shop " << shop << " for $" << price << endl;
    }

    // একটি নির্দিষ্ট মুভি সবচেয়ে কম দামে কোন ৫টি দোকানে পাওয়া যায় (O(1) to O(5) Time)
    vector<int> search(int movie) override {
        vector<int> result;
        int count = 0;
        for (auto& entry : availableMovies[movie]) {
            result.push_back(entry.second); // shop ID
            count++;
            if (count == 5) break; // সর্বোচ্চ ৫টি দোকান
        }
        return result;
    }

    // মুভি রেন্ট করা (O(log N) Time)
    void rentMovie(int shop, int movie) override {
        int price = prices[shop][movie];
        
        // Available লিস্ট থেকে বাদ দেওয়া
        availableMovies[movie].erase({price, shop});
        // Rented লিস্টে যোগ করা
        rentedMovies.insert({price, shop, movie});
        
        cout << "[System] Rented Movie " << movie << " from Shop " << shop << endl;
    }

    // মুভি ফেরত দেওয়া (O(log N) Time)
    void dropMovie(int shop, int movie) override {
        int price = prices[shop][movie];
        
        // Rented লিস্ট থেকে বাদ দেওয়া
        rentedMovies.erase({price, shop, movie});
        // Available লিস্টে যোগ করা
        availableMovies[movie].insert({price, shop});
        
        cout << "[System] Dropped Movie " << movie << " back to Shop " << shop << endl;
    }

    // সবচেয়ে সস্তা ৫টি রেন্টেড মুভি রিটার্ন করা (O(1) to O(5) Time)
    vector<vector<int>> report() override {
        vector<vector<int>> result;
        int count = 0;
        for (auto& entry : rentedMovies) {
            result.push_back({entry[1], entry[2]}); // {shop, movie}
            count++;
            if (count == 5) break;
        }
        return result;
    }
};

int main() {
    cout << "--- Abstract Movie Rental System ---" << endl;

    IMovieRental* system = new MovieRentalEngine();

    system->addMovie(1, 1, 5); // Shop 1, Movie 1, Price 5
    system->addMovie(2, 1, 3); // Shop 2, Movie 1, Price 3
    system->addMovie(3, 1, 7); // Shop 3, Movie 1, Price 7

    // মুভি ১ সার্চ করা (সবচেয়ে সস্তা দোকান ২, তারপর ১, তারপর ৩)
    vector<int> shops = system->search(1);
    cout << "\nSearch Movie 1 (Shops ordered by price): ";
    for (int s : shops) cout << s << " ";
    cout << endl;

    // দোকান ২ থেকে রেন্ট করা হলো (সবচেয়ে সস্তা)
    system->rentMovie(2, 1);
    
    // রেন্ট রিপোর্ট চেক করা
    vector<vector<int>> rpt = system->report();
    cout << "\nReport (Rented Movies): ";
    for (auto& r : rpt) cout << "[Shop:" << r[0] << ", Movie:" << r[1] << "] ";
    cout << endl;

    // মুভি ফেরত দেওয়া
    system->dropMovie(2, 1);

    delete system;
    return 0;
}


























/**
 * Topic: System Design - LeetCode 1912 (Design Movie Rental System) using Abstraction
 * File: 25_Design_Movie_Rental_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1912 প্রবলেম (Hard)। একটি মুভি রেন্টাল সিস্টেমে বিভিন্ন দোকানে বিভিন্ন দামের মুভি থাকে। 
 * ইউজার সবচেয়ে সস্তা মুভি খুঁজতে পারে, রেন্ট করতে পারে, আবার মুভি ফেরতও দিতে পারে। 
 * এতগুলো কাজ দ্রুত করার জন্য অনেকগুলো Set এবং Map একসাথে মেইনটেইন করতে হয়, যা সাধারণ 
 * ইউজারের জন্য খুবই জটিল।
 * 
 * অ্যাবস্ট্রাকশন:
 * ১. Base Class `IMovieRental`: শুধু ৫টি সিম্পল মেথড (addMovie, search, rent, drop, report) প্রোভাইড করে।
 * ২. Derived Class `MovieRentalEngine`: ভেতরের সব জটিল ডেটা স্ট্রাকচার (যেমন, set of pairs) 
 *    অ্যাবস্ট্রাক্ট বা হাইড করে রাখে।
 */