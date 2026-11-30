#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ১. Vehicle টাইপ এনাম (Enum)
enum class VehicleType {
    MOTORCYCLE,
    CAR,
    TRUCK
};

// ২. Base Vehicle Class
class Vehicle {
protected:
    string licensePlate;

public:
    Vehicle(string plate) : licensePlate(plate) {}

    // পিওর ভার্চুয়াল মেথড: প্রতিটি চাইল্ড ক্লাস বলবে তাদের পার্ক করতে কয়টি স্পট লাগে
    virtual int getSpotsNeeded() const = 0;
    virtual VehicleType getType() const = 0;

    string getLicensePlate() const { return licensePlate; }
    virtual ~Vehicle() {}
};

// ৩. Concrete Derived Class: Motorcycle
class Motorcycle : public Vehicle {
public:
    Motorcycle(string plate) : Vehicle(plate) {}

    int getSpotsNeeded() const override { return 1; }
    VehicleType getType() const override { return VehicleType::MOTORCYCLE; }
};

// ৪. Concrete Derived Class: Car
class Car : public Vehicle {
public:
    Car(string plate) : Vehicle(plate) {}

    int getSpotsNeeded() const override { return 1; }
    VehicleType getType() const override { return VehicleType::CAR; }
};

// ৫. Concrete Derived Class: Truck
class Truck : public Vehicle {
public:
    Truck(string plate) : Vehicle(plate) {}

    int getSpotsNeeded() const override { return 3; } // বড় গাড়ি তাই ৩টি স্পট পাশাপাশি লাগবে
    VehicleType getType() const override { return VehicleType::TRUCK; }
};

// ৬. Spot Class (একটি নির্দিষ্ট পার্কিং স্পট)
class ParkingSpot {
private:
    int id;
    bool isOccupied;
    VehicleType spotType;
    Vehicle* parkedVehicle; // পলিমরফিক অবজেক্ট পয়েন্টার

public:
    ParkingSpot(int spotId, VehicleType type) 
        : id(spotId), isOccupied(false), spotType(type), parkedVehicle(nullptr) {}

    bool canFitVehicle(const Vehicle* vehicle) const {
        if (isOccupied) return false;
        
        // গাড়ি টাইপ এবং স্পট টাইপ ম্যাচ করা (সহজ লজিক)
        return (int)vehicle->getType() <= (int)spotType; // মোটরসাইকেল কার/ট্রাক স্পটেও ফিট হতে পারে
    }

    bool park(Vehicle* vehicle) {
        if (!canFitVehicle(vehicle)) return false;
        parkedVehicle = vehicle;
        isOccupied = true;
        return true;
    }

    void leave() {
        parkedVehicle = nullptr;
        isOccupied = false;
    }

    int getId() const { return id; }
    bool getIsOccupied() const { return isOccupied; }
};

// ৭. ParkingLot Class (মেইন ম্যানেজার)
class ParkingLot {
private:
    vector<ParkingSpot> spots;

public:
    ParkingLot(int numSpots) {
        // ডেমো হিসেবে স্পটগুলো তৈরি
        for (int i = 1; i <= numSpots; i++) {
            if (i <= 2) spots.push_back(ParkingSpot(i, VehicleType::MOTORCYCLE));
            else if (i <= 5) spots.push_back(ParkingSpot(i, VehicleType::CAR));
            else spots.push_back(ParkingSpot(i, VehicleType::TRUCK));
        }
    }

    bool parkVehicle(Vehicle* vehicle) {
        for (ParkingSpot& spot : spots) {
            if (spot.park(vehicle)) {
                cout << "[Parking Success] Parked " << vehicle->getLicensePlate() 
                     << " in Spot ID " << spot.getId() << endl;
                return true;
            }
        }
        cout << "[Parking Failed] No available spot found for " << vehicle->getLicensePlate() << endl;
        return false;
    }
};

int main() {
    cout << "--- Parking Lot LLD Simulation ---" << endl;

    ParkingLot lot(7); // ২ মোটরসাইকেল স্পট, ৩ কার স্পট, ২ ট্রাক স্পট

    // বিভিন্ন ধরনের গাড়ি তৈরি
    Motorcycle bike("DHAKA-METRO-KA-1122");
    Car sedan("DHAKA-METRO-GHA-3344");
    Truck semi("DHAKA-CHATTOGRAM-MA-5566");

    // পলিমরফিক পার্কিং রিকোয়েস্ট
    lot.parkVehicle(&bike);
    lot.parkVehicle(&sedan);
    lot.parkVehicle(&semi);

    return 0;
}



























/**
 * Topic: System Design - Parking Lot (Low-Level Design / LLD) using Polymorphism
 * File: 21_Design_Parking_Lot.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি একটি অত্যন্ত জনপ্রিয় FAANG LLD ইন্টারভিউ প্রশ্ন। একটি পার্কিং লটে বিভিন্ন সাইজের গাড়ি 
 * (Motorcycle, Car, Truck) পার্ক করা যায় এবং প্রতিটি গাড়ি তার সাইজ অনুযায়ী আলাদা স্পট হোল্ড করে।
 * 
 * ইনহেরিটেন্স ও পলিমরফিজম ডিজাইন:
 * ১. Base Class `Vehicle`: সাধারণ প্রোপার্টি (licensePlate) এবং একটি ভার্চুয়াল মেথড `getSpotsNeeded()` 
 *    ও `getType()` ধারণ করে।
 * ২. Derived Classes: `Car`, `Motorcycle`, `Truck` তাদের আকার অনুযায়ী এই মেথডগুলো ওভাররাইড করবে। 
 *    যেমন: মোটরসাইকেলের ১টি ছোট স্পট লাগে, কারের ১টি মিডিয়াম স্পট লাগে, আর ট্রাকের ১টি বড় স্পট লাগে।
 * ৩. `ParkingLot` পলিমরফিজম ব্যবহার করে যেকোনো টাইপের গাড়ি পার্ক করতে ও স্পট মেলাতে পারে।
 */