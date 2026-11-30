#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Authentication Interface
class IAuthenticator {
public:
    virtual bool login(string identifier, string credential) = 0;
    virtual void logout() = 0;
    virtual bool verifySession() = 0;
    virtual ~IAuthenticator() {}
};

// ২. Concrete Implementation for Basic Email/Password Auth
class BasicAuth : public IAuthenticator {
private:
    bool isLoggedIn = false;

public:
    bool login(string email, string password) override {
        cout << "[BasicAuth] Hashing password and checking database for: " << email << endl;
        if (password == "secret123") {
            isLoggedIn = true;
            cout << "[BasicAuth] Login Successful!" << endl;
            return true;
        }
        cout << "[BasicAuth] Login Failed: Invalid Credentials." << endl;
        return false;
    }

    void logout() override {
        isLoggedIn = false;
        cout << "[BasicAuth] Session destroyed. Logged out." << endl;
    }

    bool verifySession() override {
        return isLoggedIn;
    }
};

// ৩. Concrete Implementation for OAuth2 (Google/Facebook login)
class OAuth2Auth : public IAuthenticator {
private:
    bool isValidToken = false;

public:
    bool login(string provider, string token) override {
        cout << "[OAuth2] Contacting " << provider << " API to verify access token..." << endl;
        // সিমুলেশন: টোকেনের লেন্থ ১৫ এর বেশি হলে ভ্যালিড ধরব
        if (token.length() > 15) {
            isValidToken = true;
            cout << "[OAuth2] " << provider << " Token Verified! Login Successful." << endl;
            return true;
        }
        cout << "[OAuth2] Token Validation Failed." << endl;
        return false;
    }

    void logout() override {
        isValidToken = false;
        cout << "[OAuth2] Token revoked. Logged out." << endl;
    }

    bool verifySession() override {
        return isValidToken;
    }
};

// ক্লায়েন্ট ফাংশন
void protectRoute(IAuthenticator* auth) {
    if (auth->verifySession()) {
        cout << "  -> Access Granted to Secure Dashboard Dashboard 🔓" << endl;
    } else {
        cout << "  -> Access Denied 🔒 Please Login first." << endl;
    }
}

int main() {
    cout << "--- Abstract Authentication Engine ---" << endl;

    IAuthenticator* basic = new BasicAuth();
    IAuthenticator* oauth = new OAuth2Auth();

    cout << "\n--- Trying Basic Auth ---" << endl;
    basic->login("siam@example.com", "secret123");
    protectRoute(basic);
    basic->logout();

    cout << "\n--- Trying OAuth2 Auth ---" << endl;
    oauth->login("Google", "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...");
    protectRoute(oauth);
    oauth->logout();

    delete basic;
    delete oauth;

    return 0;
}



























/**
 * Topic: Abstract Authentication System (Basic vs OAuth2)
 * File: 06_Abstract_Authentication.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো সিকিউর সিস্টেমে ইউজার আইডেন্টিটি ভেরিফাই করার জন্য অথেনটিকেশন মেকানিজম দরকার। 
 * আধুনিক যুগে ইউজাররা ইমেইল/পাসওয়ার্ড দিয়েও লগইন করতে পারে, আবার "Login with Google (OAuth2)" 
 * দিয়েও লগইন করতে পারে। এই ভ্যারিয়েশনগুলো অ্যাবস্ট্রাক্ট করতে আমরা ইন্টারফেস ব্যবহার করি।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IAuthenticator`: ইউজার লগইন, লগআউট ও সেশন ভেরিফিকেশনের ইন্টারফেস।
 * ২. `BasicAuth` ও `OAuth2Auth`: এরা যথাক্রমে পাসওয়ার্ড চেকিং এবং এক্সটার্নাল টোকেন 
 *    ভেরিফিকেশনের (যেমন JWT বা Google Token) লজিক ইমপ্লিমেন্ট করবে।
 */