#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Base Class
class ICompiler {
protected:
    // ভেতরের জটিল স্টেপগুলো প্রটেক্টেড এবং পিওর ভার্চুয়াল
    virtual void lexicalAnalysis(string code) = 0;
    virtual void parseSyntax() = 0;
    virtual void generateMachineCode() = 0;

public:
    // এটি হলো একমাত্র পাবলিক ইন্টারফেস (Template Method)
    void compile(string sourceCode) {
        cout << "--- Starting Compilation Process ---" << endl;
        
        lexicalAnalysis(sourceCode);
        parseSyntax();
        generateMachineCode();
        
        cout << "--- Build Succeeded! ---" << endl;
    }
    
    virtual ~ICompiler() {}
};

// ২. Concrete Implementation for C++
class CppCompiler : public ICompiler {
protected:
    void lexicalAnalysis(string code) override {
        cout << "[C++] Tokenizing source code and resolving macros (#include)..." << endl;
    }

    void parseSyntax() override {
        cout << "[C++] Building Abstract Syntax Tree (AST) using Clang front-end..." << endl;
    }

    void generateMachineCode() override {
        cout << "[C++] Generating native OS binary (.exe/.elf) using LLVM backend." << endl;
    }
};

// ৩. Concrete Implementation for Java
class JavaCompiler : public ICompiler {
protected:
    void lexicalAnalysis(string code) override {
        cout << "[Java] Scanning tokens and verifying package structure..." << endl;
    }

    void parseSyntax() override {
        cout << "[Java] Parsing syntax and verifying strict type-checking..." << endl;
    }

    void generateMachineCode() override {
        cout << "[Java] Generating Platform-Independent Bytecode (.class files) for JVM." << endl;
    }
};

int main() {
    cout << "--- Abstract Compiler Subsystem ---" << endl;

    // C++ কম্পাইলেশন
    cout << "\n[Compiling C++ Project]" << endl;
    ICompiler* gpp = new CppCompiler();
    gpp->compile("int main() { return 0; }");

    // Java কম্পাইলেশন
    cout << "\n[Compiling Java Project]" << endl;
    ICompiler* javac = new JavaCompiler();
    javac->compile("public class Main { ... }");

    delete gpp;
    delete javac;

    return 0;
}























/**
 * Topic: Abstract Compiler System (Template Method Pattern)
 * File: 16_Abstract_Compiler.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো প্রোগ্রামিং ল্যাঙ্গুয়েজের কম্পাইলার অনেকগুলো জটিল ধাপে কাজ করে: Lexical Analysis, 
 * Parsing, Optimization এবং Code Generation। সাধারণ প্রোগ্রামাররা শুধু IDE-তে "Run" বাটনে 
 * ক্লিক করে, ভেতরের এই ধাপগুলো তাদের থেকে অ্যাবস্ট্রাক্ট বা লুকায়িত থাকে।
 * 
 * আর্কিটেকচার (Template Method Pattern):
 * ১. Base Class `ICompiler`: একটি `compile()` পাবলিক মেথড আছে যা পুরো প্রসেস রান করে। 
 *    এর ভেতরে থাকা অন্যান্য সিকোয়েনশিয়াল স্টেপগুলো Protected এবং Abstract।
 * ২. Derived Classes (`CppCompiler`, `JavaCompiler`): এরা ল্যাঙ্গুয়েজ স্পেসিফিক কম্পাইলেশন 
 *    লজিক ইমপ্লিমেন্ট করে, কিন্তু ওভারঅল রান করার ফ্লো প্যারেন্ট ক্লাস কন্ট্রোল করে।
 */