#include <iostream>
#include <string>

using namespace std;

// ১. Abstract API Interface
class IApiService {
public:
    virtual string fetchData(string endpointOrQuery) = 0;
    virtual ~IApiService() {}
};

// ২. Concrete Implementation for REST API
class RestApiService : public IApiService {
private:
    string baseUrl;

public:
    RestApiService(string url) : baseUrl(url) {}

    string fetchData(string endpoint) override {
        cout << "[REST API] Sending HTTP GET request to: " << baseUrl << endpoint << endl;
        cout << "[REST API] Parsing JSON Response..." << endl;
        
        return "{ status: 200, data: 'REST User List' }";
    }
};

// ৩. Concrete Implementation for GraphQL API
class GraphQLApiService : public IApiService {
private:
    string graphqlEndpoint;

public:
    GraphQLApiService(string url) : graphqlEndpoint(url) {}

    string fetchData(string query) override {
        cout << "[GraphQL] Sending HTTP POST request to: " << graphqlEndpoint << endl;
        cout << "[GraphQL] Request Body: { \"query\": \"" << query << "\" }" << endl;
        cout << "[GraphQL] Resolving precise data fields..." << endl;
        
        return "{ data: { users: [{name: 'Siam'}, {name: 'Karim'}] } }";
    }
};

// ক্লায়েন্ট অ্যাপ্লিকেশন
void loadDashboard(IApiService* apiService) {
    cout << "\n--- Loading Dashboard ---" << endl;
    
    // ক্লায়েন্ট জানে না এটা REST নাকি GraphQL, সে শুধু স্ট্রিং পাস করে ডেটা এক্সপেক্ট করে
    string response = apiService->fetchData("/users");
    
    cout << "Dashboard UI Rendered with Data: " << response << endl;
}

int main() {
    cout << "--- Abstract API Service System ---" << endl;

    // REST API ব্যবহার করে ড্যাশবোর্ড লোড করা
    IApiService* restApi = new RestApiService("https://api.mycompany.com/v1");
    loadDashboard(restApi);

    // পরবর্তীতে সিস্টেমকে আপগ্রেড করে GraphQL এ শিফট করা (loadDashboard এর লজিক অপরিবর্তিত)
    IApiService* graphqlApi = new GraphQLApiService("https://api.mycompany.com/graphql");
    
    // GraphQL এর জন্য কোয়েরি স্ট্রিং পাঠানো হচ্ছে
    loadDashboard(graphqlApi);

    delete restApi;
    delete graphqlApi;

    return 0;
}























/**
 * Topic: Abstract API Service (REST vs GraphQL)
 * File: 10_Abstract_API_Service.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যেকোনো ক্লায়েন্ট অ্যাপ্লিকেশনে (যেমন: মোবাইল অ্যাপ বা ওয়েবসাইট) সার্ভার থেকে ডেটা আনার জন্য 
 * API কল করা হয়। সার্ভার REST আর্কিটেকচারে চলতে পারে অথবা GraphQL এ চলতে পারে। 
 * ক্লায়েন্ট অ্যাপের ভেতরের লজিক যাতে পরিবর্তন করতে না হয়, তাই API লেয়ারটিকে অ্যাবস্ট্রাক্ট রাখা হয়।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IApiService`: ডেটা ফেচ (fetch) করার জন্য একটি সাধারণ ইন্টারফেস।
 * ২. Derived Classes (`RestApiService`, `GraphQLApiService`): এরা ইন্টারফেসটিকে ইনহেরিট করে 
 *    নিজস্ব নেটওয়ার্কিং প্রোটোকল এবং কুয়েরি বিল্ডার লজিক ইমপ্লিমেন্ট করবে।
 */