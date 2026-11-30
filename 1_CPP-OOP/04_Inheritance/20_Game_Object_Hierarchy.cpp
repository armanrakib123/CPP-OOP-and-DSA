#include <iostream>
#include <string>
#include <vector>

using namespace std;

// লেভেল ১: Base Game Object Class
class GameObject {
protected:
    string id;
    int x, y;

public:
    GameObject(string objId, int startX, int startY) : id(objId), x(startX), y(startY) {}

    // গেম আপডেট মেথড (প্রতি ফ্রেমে যা ঘটবে)
    virtual void update() = 0;

    void displayPosition() const {
        cout << id << " is at position (" << x << ", " << y << ")" << endl;
    }

    virtual ~GameObject() {}
};

// লেভেল ২: Player Class
class Player : public GameObject {
private:
    int health;

public:
    Player(string objId, int startX, int startY, int hp) 
        : GameObject(objId, startX, startY), health(hp) {}

    void update() override {
        // প্লেয়ার ইনপুট পেয়ে ডানে সরছে (x অক্ষ বরাবর ১ বৃদ্ধি)
        x += 1;
        cout << "[Player Update] Input received: Player moved right." << endl;
    }

    void takeDamage(int amount) {
        health -= amount;
        cout << id << " took " << amount << " damage. Health left: " << health << endl;
    }
};

// লেভেল ২: Enemy Class
class Enemy : public GameObject {
private:
    int damageAmount;

public:
    Enemy(string objId, int startX, int startY, int dmg) 
        : GameObject(objId, startX, startY), damageAmount(dmg) {}

    void update() override {
        // এনিমি AI সিস্টেম প্লেয়ারকে ফলো করছে (x অক্ষ বরাবর বামে সরছে)
        x -= 1;
        cout << "[Enemy Update] AI pathfinding: Enemy moved left towards the player." << endl;
    }

    void attack(Player& player) {
        cout << id << " attacks!" << endl;
        player.takeDamage(damageAmount);
    }
};

int main() {
    cout << "--- Game Object Hierarchy Simulation ---" << endl;

    // প্লেয়ার ও এনিমি তৈরি করা
    Player hero("Player_Hero", 5, 0, 100);
    Enemy orc("Enemy_Orc", 15, 0, 15);

    // গেমের সমস্ত অবজেক্টকে একটি ভেক্টরে রাখা
    vector<GameObject*> gameWorld;
    gameWorld.push_back(&hero);
    gameWorld.push_back(&orc);

    // গেম লুপের ডেমো (Game Loop Sim - 2 frames)
    for (int frame = 1; frame <= 2; frame++) {
        cout << "\n--- Game Frame: " << frame << " ---" << endl;
        
        // সমস্ত অবজেক্টকে একসাথে আপডেট করা (Polymorphism)
        for (GameObject* obj : gameWorld) {
            obj->update();
            obj->displayPosition();
        }
    }

    // এনিমি প্লেয়ারকে অ্যাটাক করছে
    cout << "\n--- Combat Phase ---" << endl;
    orc.attack(hero);

    return 0;
}
























/**
 * Topic: Game Object Hierarchy (Game Engine Design Pattern)
 * File: 20_Game_Object_Hierarchy.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো গেম ইঞ্জিনে (যেমন Unreal Engine, Unity, Godot) সমস্ত অবজেক্টকে একটি কমন লুপ এবং ইনহেরিটেন্সে 
 * রাখার জন্য 'Game Object Hierarchy' ব্যবহার করা হয়।
 * 
 * জেনারেশন লেভেল:
 *              [ GameObject ] (Base / Entity)
 *             /             \
 *       [ Player ]        [ Enemy ] (Hierarchical)
 * 
 * রুলস:
 * ১. `GameObject` এ আইডি এবং স্থানাঙ্ক (x, y) থাকবে। এতে একটি ভার্চুয়াল `update()` মেথড থাকবে যা গেমের প্রতি ফ্রেমে ট্রিগার হয়।
 * ২. `Player` এ প্লেয়ারের নিজস্ব স্বাস্থ্য (health) থাকবে এবং `update()` এ ইউজারের কিবোর্ড ইনপুট সিমুলেট করা হবে।
 * ৩. `Enemy` তে শত্রুর ক্ষয়ক্ষতি (damage) ক্ষমতা থাকবে এবং `update()` এ প্লেয়ারের দিকে এগিয়ে আসার AI সিমুলেট করা হবে।
 */
