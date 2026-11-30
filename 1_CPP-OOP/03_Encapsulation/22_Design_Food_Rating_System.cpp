#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <set>

using namespace std;

class FoodRatings {
private:
    // প্রাইভেট ডেটা: বাইরের কেউ সরাসরি এগুলো এক্সেস করতে পারবে না
    unordered_map<string, int> foodToRating;
    unordered_map<string, string> foodToCuisine;
    
    // Set stores pairs of {-rating, foodName}
    unordered_map<string, set<pair<int, string>>> cuisineToRanking;

public:
    // কনস্ট্রাক্টর
    FoodRatings(vector<string>& foods, vector<string>& cuisines, vector<int>& ratings) {
        for (size_t i = 0; i < foods.size(); ++i) {
            string food = foods[i];
            string cuisine = cuisines[i];
            int rating = ratings[i];

            // ১. ডেটা ম্যাপগুলোতে স্টোর করা হচ্ছে
            foodToRating[food] = rating;
            foodToCuisine[food] = cuisine;

            // ২. রেটিং নেগেটিভ করে সেটে রাখা হচ্ছে যাতে হাইয়েস্ট রেটিং প্রথমে থাকে
            cuisineToRanking[cuisine].insert({-rating, food});
        }
    }

    // রেটিং পরিবর্তন করার মেথড
    void changeRating(string food, int newRating) {
        string cuisine = foodToCuisine[food];
        int oldRating = foodToRating[food];

        // ১. পুরনো রেটিংটি সেট থেকে ডিলিট করা
        cuisineToRanking[cuisine].erase({-oldRating, food});

        // ২. নতুন রেটিং আপডেট এবং সেটে পুনরায় ইনসার্ট করা
        foodToRating[food] = newRating;
        cuisineToRanking[cuisine].insert({-newRating, food});
    }

    // সবচেয়ে বেশি রেটিং প্রাপ্ত খাবার খোঁজার মেথড
    string highestRated(string cuisine) {
        // সেটের প্রথম উপাদানটি (begin) হলো হাইয়েস্ট রেটিং (যেহেতু আমরা নেগেটিভ করে রেখেছিলাম)
        return cuisineToRanking[cuisine].begin()->second;
    }
};

int main() {
    vector<string> foods = {"kimchi", "miso", "sushi", "moussaka", "ramen", "bulgogi"};
    vector<string> cuisines = {"korean", "japanese", "japanese", "greek", "japanese", "korean"};
    vector<int> ratings = {9, 12, 8, 15, 14, 7};

    cout << "--- Initializing Food Ratings System ---" << endl;
    FoodRatings fr(foods, cuisines, ratings);

    // ১. কোরিয়ান খাবারের মধ্যে হাইয়েস্ট রেটিং (kimchi: 9)
    cout << "Highest rated Korean food: " << fr.highestRated("korean") << " (Expected: kimchi)" << endl;

    // ২. জাপানিজ খাবারের মধ্যে হাইয়েস্ট রেটিং (ramen: 14)
    cout << "Highest rated Japanese food: " << fr.highestRated("japanese") << " (Expected: ramen)" << endl;

    // ৩. রেটিং আপডেট করা
    cout << "\nChanging 'sushi' rating to 16..." << endl;
    fr.changeRating("sushi", 16);

    // ৪. আপডেটের পর জাপানিজ খাবারের হাইয়েস্ট রেটিং (এখন sushi: 16)
    cout << "Highest rated Japanese food now: " << fr.highestRated("japanese") << " (Expected: sushi)" << endl;

    // ৫. রেটিং আপডেট করে টাই (Tie) পরিস্থিতি তৈরি করা
    cout << "\nChanging 'ramen' rating to 16..." << endl;
    fr.changeRating("ramen", 16);

    // ৬. টাই হলে অ্যালফাবেটিকালি ছোট নাম আসবে ('ramen' < 'sushi')
    cout << "Highest rated Japanese food (Tie-breaker): " << fr.highestRated("japanese") << " (Expected: ramen)" << endl;

    return 0;
}

































/**
 * Topic: System Design - LeetCode 2353 (Design a Food Rating System)
 * File: 22_Design_Food_Rating_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 2353 (Design a Food Rating System) প্রবলেম।
 * এখানে আমরা বিভিন্ন কুইজিন (Cuisine) এর আওতাভুক্ত খাবারগুলোর রেটিং ম্যানেজ করার একটি সিস্টেম তৈরি করব।
 * 
 * রুলস:
 * ১. `changeRating(food, newRating)`: নির্দিষ্ট খাবারের রেটিং আপডেট করবে।
 * ২. `highestRated(cuisine)`: নির্দিষ্ট কুইজিনের সবচেয়ে বেশি রেটিং প্রাপ্ত খাবারের নাম রিটার্ন করবে। 
 *    যদি একাধিক খাবারের রেটিং সমান হয়, তবে নামের অ্যালফাবেটিকাল অর্ডারে (lexicographically smaller) যেটি আগে সেটি রিটার্ন করবে।
 * 
 * এনক্যাপসুলেটেড ডেটা স্ট্রাকচার (Data Hiding):
 * - `unordered_map<string, int> foodToRating`: খাবার থেকে তার রেটিং ট্র্যাক করবে।
 * - `unordered_map<string, string> foodToCuisine`: খাবারটি কোন কুইজিনের তা ট্র্যাক করবে।
 * - `unordered_map<string, set<pair<int, string>>> cuisineToRanking`: একটি কুইজিনের অধীনে খাবারগুলোকে রেটিং অনুযায়ী সর্ট করে রাখবে।
 *   - ট্রিক: আমরা রেটিংকে নেগেটিভ (-rating) করে সেটে রাখব! ফলে সবচেয়ে বেশি রেটিংটি সেটের একদম প্রথমে (begin) থাকবে।
 *   - সমান রেটিংয়ের ক্ষেত্রে `pair` এর দ্বিতীয় অংশ (string foodName) অনুযায়ী স্বয়ংক্রিয়ভাবে অ্যালফাবেটিকাল সর্ট হয়ে যাবে।
 */