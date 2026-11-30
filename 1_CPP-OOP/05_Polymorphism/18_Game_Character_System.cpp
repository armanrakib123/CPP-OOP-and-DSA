#include <iostream>
#include <string>

using namespace std;

// ১. Base Class
class Character {
protected:
    string name;
    int health;

public:
    Character(string n, int hp) : name(n), health(hp) {}

    // পিওর ভার্চুয়াল অ্যাটাক মেথড
    virtual void attack(Character& target) = 0;

    // ক্ষতি শিকার করার সাধারণ মেথড
    virtual void takeDamage(int amount) {
        health -= amount;
        if (health < 0) health = 0;
        cout << name << " took " << amount << " damage. Health: " << health << endl;
        if (health == 0) {
            cout << name << " has been defeated! 💀" << endl;
        }
    }

    string getName() const { return name; }
    int getHealth() const { return health; }
    virtual ~Character() {}
};

// ২. Warrior Class (যোদ্ধা)
class Warrior : public Character {
private:
    int swordDamage;

public:
    Warrior(string n, int hp, int dmg) : Character(n, hp), swordDamage(dmg) {}

    void attack(Character& target) override {
        cout << "[Warrior] " << name << " swings their giant sword at " << target.getName() << "!" << endl;
        target.takeDamage(swordDamage); // পলিমরফিক কল
    }
};

// ৩. Mage Class (জাদুকর)
class Mage : public Character {
private:
    int spellDamage;

public:
    Mage(string n, int hp, int dmg) : Character(n, hp), spellDamage(dmg) {}

    void attack(Character& target) override {
        cout << "[Mage] " << name << " casts a blazing Fireball at " << target.getName() << "!" << endl;
        target.takeDamage(spellDamage); // পলিমরফিক কল
    }
};

int main() {
    cout << "--- Game Combat Phase (Polymorphism) ---" << endl;

    Warrior thorin("Thorin the Shield", 120, 20);
    Mage gandalf("Gandalf the Grey", 80, 25);

    cout << "\nCharacter Profiles:" << endl;
    cout << thorin.getName() << " (HP: " << thorin.getHealth() << ")" << endl;
    cout << gandalf.getName() << " (HP: " << gandalf.getHealth() << ")" << endl;

    cout << "\n--- Combat Commences ---" << endl;
    
    // ১. ওয়ারিয়র জাদুকরকে আক্রমণ করল
    thorin.attack(gandalf);

    // ২. জাদুকর ওয়ারিয়রকে পাল্টা আক্রমণ করল
    if (gandalf.getHealth() > 0) {
        gandalf.attack(thorin);
    }

    return 0;
}






















/**
 * Topic: Game Character Combat System (Polymorphism)
 * File: 18_Game_Character_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * গেম ডেভেলপমেন্টে বিভিন্ন ধরণের ক্যারেক্টার ক্লাস (Warrior, Mage, Archer) ডিজাইন করতে পলিমরফিজম ব্যবহার করা হয়।
 * 
 * জেনারেশন লেভেল:
 *              [ Character ] (Abstract Base)
 *             /             \
 *       [ Warrior ]        [ Mage ]
 * 
 * রুলস:
 * ১. `Character` ক্লাসে একটি পিওর ভার্চুয়াল মেথড `attack(Character& target)` থাকবে।
 * ২. `Warrior` ক্লাসের অ্যাটাক হবে তলোয়ার দিয়ে (Melee Sword Attack)।
 * ৩. `Mage` ক্লাসের অ্যাটাক হবে ম্যাজিক স্পেল দিয়ে (Fireball Spell Attack)।
 * ৪. একে অন্যকে অ্যাটাক করার সময় রান-টাইম পলিমরফিক ডিসপ্যাচের মাধ্যমে ড্যামেজ হিসাব হবে।
 */