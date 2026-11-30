#include <iostream>
#include <string>
#include <vector>
#include <stack>

using namespace std;

// ১. Abstract Base Class
class Node {
public:
    virtual int evaluate() = 0; // Pure Virtual Method
    virtual ~Node() {}
};

// ২. Concrete Class: Numeric Node (সংখ্যা নোড)
class NumericNode : public Node {
private:
    int val;

public:
    NumericNode(int v) : val(v) {}

    int evaluate() override {
        return val; // সংখ্যার ভ্যালু সরাসরি রিটার্ন করে
    }
};

// ৩. Concrete Class: Operator Node (অপারেটর নোড)
class OperatorNode : public Node {
private:
    char op;
    Node* left;
    Node* right;

public:
    OperatorNode(char operation, Node* l, Node* r) : op(operation), left(l), right(r) {}

    int evaluate() override {
        // বাম এবং ডান সাব-ট্রি রিকার্সিভলি ইভ্যালুয়েট করা
        int leftVal = left->evaluate();
        int rightVal = right->evaluate();

        switch (op) {
            case '+': return leftVal + rightVal;
            case '-': return leftVal - rightVal;
            case '*': return leftVal * rightVal;
            case '/': return leftVal / rightVal;
            default: return 0;
        }
    }

    // চাইল্ড নোডগুলো ডিলিট করার জন্য ডেসট্রাক্টর (Memory Leak Prevention)
    ~OperatorNode() {
        delete left;
        delete right;
    }
};

// ৪. Expression Tree Builder (Postfix notation থেকে ট্রি তৈরি করা)
class ExpressionTreeBuilder {
public:
    Node* buildTree(vector<string>& postfix) {
        stack<Node*> st;

        for (string token : postfix) {
            // যদি টোকেনটি অপারেটর হয়
            if (token == "+" || token == "-" || token == "*" || token == "/") {
                Node* rightChild = st.top(); st.pop();
                Node* leftChild = st.top(); st.pop();
                
                // নতুন অপারেটর নোড তৈরি এবং স্ট্যাকে পুশ
                Node* opNode = new OperatorNode(token[0], leftChild, rightChild);
                st.push(opNode);
            } 
            // যদি সংখ্যা হয়
            else {
                Node* numNode = new NumericNode(stoi(token));
                st.push(numNode);
            }
        }
        return st.top(); // ট্রির রুট নোড রিটার্ন
    }
};

int main() {
    // Postfix expression: "3 4 + 2 * 7 -" => (3 + 4) * 2 - 7 = 7
    vector<string> postfix = {"3", "4", "+", "2", "*", "7", "-"};

    cout << "--- Building Expression Tree ---" << endl;
    ExpressionTreeBuilder builder;
    Node* root = builder.buildTree(postfix);

    // রুট থেকে রিকার্সিভ ইভ্যালুয়েশন চালানো
    cout << "\nEvaluating Equation..." << endl;
    int result = root->evaluate();
    cout << "Final Result: " << result << " (Expected: 7)" << endl;

    // ট্রির মেমরি ডিলিট (রুট ডিলিট করলে OperatorNode এর ডেসট্রাক্টর বাকি চাইল্ডগুলো ডিলিট করবে)
    delete root;

    return 0;
}



























/**
 * Topic: System Design - LeetCode 1628 (Design an Expression Tree With Evaluate Function)
 * File: 27_Design_Expression_Tree.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * এটি LeetCode 1628 প্রবলেম। এখানে আমরা ইনহেরিটেন্স এবং অ্যাবস্ট্রাকশন ব্যবহার করে একটি 
 * ম্যাথমেটিক্যাল এক্সপ্রেশন ট্রি (Expression Tree) ডিজাইন করব যা গাণিতিক সমীকরণ রিকাসিভলি ইভ্যালুয়েট করবে।
 * 
 * ইনহেরিটেন্স স্ট্রাকচার:
 * ১. Abstract Base Class `Node`: এতে একটি পিওর ভার্চুয়াল মেথড `evaluate()` থাকবে।
 * ২. Derived Class `NumericNode : public Node`: এটি একটি সাধারণ সংখ্যার নোড। এটি সরাসরি মান রিটার্ন করে।
 * ৩. Derived Class `OperatorNode : public Node`: এটি একটি অপারেটর নোড (যেমন +, -, *, /), যা তার বাম 
 *    এবং ডান চাইল্ড নোডের মান রিকার্সিভলি ইভ্যালুয়েট করে অপারেশন পারফর্ম করবে।
 */