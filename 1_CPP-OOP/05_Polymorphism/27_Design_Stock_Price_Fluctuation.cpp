#include <iostream>
#include <map>
#include <set>

using namespace std;

// ১. Base Interface
class StockDataEngine {
public:
    virtual void update(int timestamp, int price) = 0;
    virtual int current() = 0;
    virtual int maximum() = 0;
    virtual int minimum() = 0;
    virtual ~StockDataEngine() {}
};

// ২. Concrete Optimized Implementation
class OptimizedStockPrice : public StockDataEngine {
private:
    map<int, int> timeToPrice;    // Time -> Price (অটো সর্টেড থাকে, তাই শেষে সর্বশেষ টাইম পাওয়া যায়)
    multiset<int> priceFrequencies; // Price এর মাল্টিসেট (সর্বোচ্চ/সর্বনিম্ন দাম বের করার জন্য)

public:
    OptimizedStockPrice() {}

    // দাম আপডেট বা ইনসার্ট করা
    void update(int timestamp, int price) override {
        // যদি এই টাইমস্ট্যাম্পে আগে থেকেই কোনো দাম থাকে, তবে সেটি মাল্টিসেট থেকে ডিলিট করতে হবে
        if (timeToPrice.count(timestamp)) {
            int oldPrice = timeToPrice[timestamp];
            // .erase(value) কল করলে ওই ভ্যালুর সবগুলো ইনস্ট্যান্স ডিলিট হয়ে যায়। 
            // তাই আমরা find() দিয়ে একটি নির্দিষ্ট ইনস্ট্যান্স মুছে ফেলি।
            priceFrequencies.erase(priceFrequencies.find(oldPrice));
        }

        // ম্যাপে নতুন দাম আপডেট করা
        timeToPrice[timestamp] = price;
        // মাল্টিসেটে নতুন দাম অ্যাড করা
        priceFrequencies.insert(price);
    }

    // সর্বশেষ আপডেট হওয়া দাম (ম্যাপের সবার শেষের ইলিমেন্টটিই লেটেস্ট টাইমস্ট্যাম্প)
    int current() override {
        return timeToPrice.rbegin()->second;
    }

    // সর্বোচ্চ দাম (মাল্টিসেটের শেষের ভ্যালু)
    int maximum() override {
        return *priceFrequencies.rbegin();
    }

    // সর্বনিম্ন দাম (মাল্টিসেটের শুরুর ভ্যালু)
    int minimum() override {
        return *priceFrequencies.begin();
    }
};

int main() {
    cout << "--- Stock Price Fluctuation System ---" << endl;

    // পলিমরফিক পয়েন্টার
    StockDataEngine* stock = new OptimizedStockPrice();

    // টাইম ১ এ দাম ১০
    stock->update(1, 10);
    // টাইম ২ এ দাম ৫
    stock->update(2, 5);

    cout << "Current Price: " << stock->current() << " (Expected: 5)" << endl;
    cout << "Max Price: " << stock->maximum() << " (Expected: 10)" << endl;
    cout << "Min Price: " << stock->minimum() << " (Expected: 5)" << endl;

    // টাইম ১ এর দাম ১০ থেকে পরিবর্তন হয়ে ৩ হয়ে গেল (Correction in data)
    cout << "\nCorrecting price at timestamp 1 to 3..." << endl;
    stock->update(1, 3);

    cout << "Max Price: " << stock->maximum() << " (Expected: 5)" << endl;
    cout << "Min Price: " << stock->minimum() << " (Expected: 3)" << endl;

    // টাইম ৪ এ দাম ২
    stock->update(4, 2);
    cout << "\nCurrent Price: " << stock->current() << " (Expected: 2)" << endl;
    cout << "Min Price: " << stock->minimum() << " (Expected: 2)" << endl;

    delete stock;
    return 0;
}

























/**
 * Topic: System Design - LeetCode 2034 (Stock Price Fluctuation) using Polymorphism
 * File: 27_Design_Stock_Price_Fluctuation.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 2034 প্রবলেম। একটি শেয়ার বাজারের রিয়েল-টাইম ডাটা স্ট্রিমে বিভিন্ন টাইমস্ট্যাম্পে 
 * শেয়ারের দাম আপডেট হবে। আমাদেরকে যেকোনো সময় বর্তমান (সর্বশেষ) দাম, সর্বোচ্চ দাম এবং সর্বনিম্ন দাম বের করতে হবে।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `StockDataEngine`: শেয়ার বাজারের পলিমরফিক ইন্টারফেস। 
 * ২. Derived Class `OptimizedStockPrice`: এটি একটি `map` (টাইমস্ট্যাম্প টু প্রাইস ট্র্যাকিংয়ের জন্য) এবং 
 *    একটি `multiset` (দ্রুত সর্বোচ্চ/সর্বনিম্ন দাম বের করার জন্য) ব্যবহার করবে।
 */