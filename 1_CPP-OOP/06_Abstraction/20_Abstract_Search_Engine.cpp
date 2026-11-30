#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Search Interface
class ISearchEngine {
public:
    virtual void indexDocument(int docId, string text) = 0;
    virtual void search(string query) = 0;
    virtual ~ISearchEngine() {}
};

// ২. Concrete Implementation for Elasticsearch
class ElasticsearchEngine : public ISearchEngine {
public:
    void indexDocument(int docId, string text) override {
        cout << "[Elasticsearch] Tokenizing text and updating Inverted Index for DocID: " << docId << endl;
    }

    void search(string query) override {
        cout << "[Elasticsearch] Running Distributed MapReduce Search for: '" << query << "'" << endl;
        cout << "  -> Found 3 matching documents (Scored by BM25 Algorithm)." << endl;
    }
};

// ৩. Concrete Implementation for Apache Solr
class SolrEngine : public ISearchEngine {
public:
    void indexDocument(int docId, string text) override {
        cout << "[Apache Solr] Parsing text using Lucene Analyzer and committing to Core..." << endl;
    }

    void search(string query) override {
        cout << "[Apache Solr] Querying Lucene Index for: '" << query << "'" << endl;
        cout << "  -> Found 3 matching documents (Scored by TF-IDF Algorithm)." << endl;
    }
};

// ক্লায়েন্ট ফাংশন (Search Service)
void syncProductDatabase(ISearchEngine* searchEngine) {
    cout << "\n--- Syncing Products to Search Engine ---" << endl;
    searchEngine->indexDocument(101, "Apple iPhone 15 Pro Max 256GB");
    searchEngine->indexDocument(102, "Samsung Galaxy S24 Ultra 512GB");
    
    cout << "\n--- Performing User Search ---" << endl;
    searchEngine->search("iPhone 15");
}

int main() {
    cout << "--- Abstract Search Engine Framework ---" << endl;

    // ই-কমার্স প্লাটফর্মের জন্য Elasticsearch ব্যবহার
    cout << "\n[Configuring Search Backend: Elasticsearch]" << endl;
    ISearchEngine* elastic = new ElasticsearchEngine();
    syncProductDatabase(elastic);

    // অথবা, ভিন্ন একটি সার্ভিসে Solr ব্যবহার
    cout << "\n[Configuring Search Backend: Apache Solr]" << endl;
    ISearchEngine* solr = new SolrEngine();
    syncProductDatabase(solr);

    delete elastic;
    delete solr;

    return 0;
}
























/**
 * Topic: Abstract Search Engine (Elasticsearch vs Apache Solr)
 * File: 20_Abstract_Search_Engine.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো বড় ই-কমার্স বা ওয়েবসাইটে "Full-Text Search" ইমপ্লিমেন্ট করার জন্য সার্চ ইঞ্জিন 
 * (যেমন: Elasticsearch বা Solr) ব্যবহার করা হয়। এই ইঞ্জিনগুলো টেক্সট অ্যানালাইসিস, টোকেনাইজেশন 
 * এবং ইনভার্টেড ইনডেক্সিং (Inverted Indexing) এর মতো অত্যন্ত জটিল কাজ করে। 
 * অ্যাবস্ট্রাকশন ব্যবহার করে আমরা এই কাজগুলোকে হাইড করে একটি সহজ API তৈরি করি।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `ISearchEngine`: ডকুমেন্ট ইনডেক্স করা এবং সার্চ করার অ্যাবস্ট্রাক্ট ইন্টারফেস।
 * ২. Derived Classes (`ElasticsearchEngine`, `SolrEngine`): এরা আন্ডারলাইং হাই-পারফরম্যান্স 
 *    অ্যালগরিদম এবং লুসিন (Lucene) কোর প্রসেসিং ইমপ্লিমেন্ট করে।
 */
