#include <iostream>
#include <string>
#include <vector>

using namespace std;

enum class Role {
    Admin,
    Moderator,
    RegularUser
};

// রোলের নাম রিডাবল স্ট্রিং করার জন্য হেল্পার ফাংশন
string roleToString(Role r) {
    switch (r) {
        case Role::Admin: return "Admin";
        case Role::Moderator: return "Moderator";
        case Role::RegularUser: return "Regular User";
    }
    return "Unknown";
}

class User {
private:
    string username;
    string email;
    string passwordHash; // সুরক্ষার জন্য পাসওয়ার্ড হ্যাশ করে রাখা হয়
    Role userRole;
    bool isLoggedIn = false;

    // সিক্রেট মেথড: পাসওয়ার্ড হ্যাশ করার মক (Mock) ফাংশন
    string mockHash(const string &pass) {
        return pass + "_hashed_123"; // সাধারণ ডেমো হ্যাশিং
    }

public:
    // কনস্ট্রাক্টর
    User(string u, string e, string pass, Role role) {
        username = u;
        email = e;
        passwordHash = mockHash(pass); // ডিরেক্ট পাসওয়ার্ড সেভ না করে হ্যাশ সেভ করা হলো
        userRole = role;
    }

    // লগইন মেথড
    bool login(const string &enteredPassword) {
        if (isLoggedIn) {
            cout << username << " is already logged in." << endl;
            return true;
        }

        if (mockHash(enteredPassword) == passwordHash) {
            isLoggedIn = true;
            cout << "Login Successful! Welcome, " << username << " (" << roleToString(userRole) << ")" << endl;
            return true;
        } else {
            cout << "Login Failed: Invalid password for user " << username << endl;
            return false;
        }
    }

    // লগআউট মেথড
    void logout() {
        if (isLoggedIn) {
            isLoggedIn = false;
            cout << username << " has successfully logged out." << endl;
        } else {
            cout << username << " is already offline." << endl;
        }
    }

    // সুরক্ষিত মেথড: শুধুমাত্র এডমিন ড্যাশবোর্ড অ্যাক্সেস করতে পারবে
    void accessAdminDashboard() {
        if (!isLoggedIn) {
            cout << "Access Denied: Please login first." << endl;
            return;
        }

        if (userRole == Role::Admin) {
            cout << "ACCESS GRANTED: Welcome Admin '" << username << "' to the Control Panel." << endl;
        } else {
            cout << "ACCESS DENIED: Role '" << roleToString(userRole) << "' does not have Admin privileges." << endl;
        }
    }

    // ইউজার প্রোফাইল প্রদর্শন
    void displayProfile() {
        cout << "--- User Profile ---" << endl;
        cout << "Username: " << username << endl;
        cout << "Email   : " << email << endl;
        cout << "Role    : " << roleToString(userRole) << endl;
        cout << "Status  : " << (isLoggedIn ? "Online" : "Offline") << endl;
        cout << "--------------------" << endl;
    }
};

int main() {
    // দুটি ভিন্ন রোলের ইউজার তৈরি করা হলো
    User adminUser("super_admin", "admin@faang.com", "AdminPass123", Role::Admin);
    User normalUser("johndoe", "john@gmail.com", "johnPassword", Role::RegularUser);

    // ১. লগইন ছাড়া অ্যাক্সেস করার চেষ্টা
    cout << "Testing Access without login:" << endl;
    adminUser.accessAdminDashboard();
    cout << "-----------------------------------------------" << endl;

    // ২. নরমাল ইউজারের লগইন ও এডমিন প্যানেলে ঢোকার চেষ্টা
    cout << "\nTesting Regular User login and access:" << endl;
    normalUser.login("wrongPassword"); // ভুল পাসওয়ার্ড টেস্ট
    normalUser.login("johnPassword");  // সঠিক পাসওয়ার্ড
    normalUser.accessAdminDashboard(); // ব্যর্থ হবে, কারণ সে Admin নয়
    normalUser.logout();
    cout << "-----------------------------------------------" << endl;

    // ৩. এডমিন ইউজারের লগইন ও এডমিন প্যানেলে সফল প্রবেশ
    cout << "\nTesting Admin User login and access:" << endl;
    adminUser.login("AdminPass123");
    adminUser.accessAdminDashboard(); // সফল হবে
    adminUser.displayProfile();
    adminUser.logout();

    return 0;
}
























/**
 * Topic: Basic OOP Design - User Authentication & Role System
 * File: 21_Basic_OOP_Design_User.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * FAANG ইন্টারভিউতে সিস্টেম ডিজাইনের বেসিক লেভেলে ক্লাস ডিজাইন করতে বলা হয়। 
 * এখানে আমরা একটি সম্পূর্ণ 'User' ক্লাস ডিজাইন করব যা রিয়াল-ওয়ার্ল্ড মেথড কভার করবে:
 * ১. ইউজার রোল (User Roles): যেমন- Admin, Moderator, User.
 * ২. অথেনটিকেশন (Authentication): পাসওয়ার্ড ম্যাচিং (Mocked Hashing) ও লগইন/লগআউট স্টেট।
 * ৩. মেম্বার ফাংশন প্রোটেকশন: ইউজার যদি লগইন না থাকে, তবে সে কোনো স্পেশাল কাজ করতে পারবে না।
 */