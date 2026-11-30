#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Interface
class ISocialLogin {
public:
    virtual bool authenticate() = 0;
    virtual string getUserProfile() = 0;
    virtual ~ISocialLogin() {}
};

// ২. Concrete Implementation for Google
class GoogleLogin : public ISocialLogin {
private:
    bool verifyOAuthSignature() {
        cout << "[Google] Verifying JWT Signature via Google OAuth API..." << endl;
        return true;
    }

public:
    bool authenticate() override {
        cout << "\n--- Initiating Google Login ---" << endl;
        cout << "[Google] Redirecting user to accounts.google.com..." << endl;
        return verifyOAuthSignature();
    }

    string getUserProfile() override {
        return "{ name: 'Imran', email: 'imran@gmail.com', provider: 'Google' }";
    }
};

// ৩. Concrete Implementation for GitHub
class GithubLogin : public ISocialLogin {
private:
    bool checkGithubToken() {
        cout << "[GitHub] Validating Personal Access Token via api.github.com..." << endl;
        return true;
    }

public:
    bool authenticate() override {
        cout << "\n--- Initiating GitHub Login ---" << endl;
        cout << "[GitHub] Redirecting user to github.com/login/oauth..." << endl;
        return checkGithubToken();
    }

    string getUserProfile() override {
        return "{ username: 'imran-dev', repos: 42, provider: 'GitHub' }";
    }
};

// ক্লায়েন্ট অ্যাপ্লিকেশন
void processLogin(ISocialLogin* loginService) {
    if (loginService->authenticate()) {
        cout << "[App] Login Successful!" << endl;
        cout << "[App] Fetching Profile: " << loginService->getUserProfile() << endl;
    } else {
        cout << "[App] Login Failed!" << endl;
    }
}

int main() {
    cout << "--- Abstract Social Login Framework ---" << endl;

    // ইউজার গুগলে ক্লিক করলে
    ISocialLogin* googleAuth = new GoogleLogin();
    processLogin(googleAuth);

    // ইউজার গিটহাবে ক্লিক করলে
    ISocialLogin* githubAuth = new GithubLogin();
    processLogin(githubAuth);

    delete googleAuth;
    delete githubAuth;

    return 0;
}



























/**
 * Topic: Abstract Social Login System
 * File: 09_Abstract_Social_Login.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * মডার্ন ওয়েবসাইটগুলোতে ইউজারের সুবিধার্থে একাধিক সোশ্যাল লগইন (Google, Facebook, GitHub) 
 * অপশন থাকে। প্রতিটি প্রোভাইডারের API কল করার নিয়ম ভিন্ন। এই ভিন্নতাকে একটি সাধারণ 
 * ইন্টারফেস দিয়ে অ্যাবস্ট্রাক্ট করা হয়।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `ISocialLogin`: একটি পিওর ভার্চুয়াল ইন্টারফেস যা `authenticate()` প্রোভাইড করে।
 * ২. Derived Classes: `GoogleLogin`, `FacebookLogin`, `GithubLogin` এদের নিজস্ব API রিকোয়েস্ট 
 *    ও সিকিউরিটি লজিক হাইড (Hide) করে রাখে।
 */