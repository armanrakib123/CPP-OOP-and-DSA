#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Cloud Interface
class ICloudProvider {
public:
    virtual void deployServer(string serverName) = 0;
    virtual void scaleUp(int additionalInstances) = 0;
    virtual ~ICloudProvider() {}
};

// ২. Concrete Implementation for Amazon Web Services (AWS)
class AWSProvider : public ICloudProvider {
public:
    void deployServer(string serverName) override {
        cout << "[AWS] Launching EC2 Instance (t3.micro) for: " << serverName << endl;
        cout << "[AWS] Attaching Elastic IP and Security Groups..." << endl;
    }

    void scaleUp(int additionalInstances) override {
        cout << "[AWS] Triggering Auto Scaling Group to add " << additionalInstances << " more EC2 instances." << endl;
    }
};

// ৩. Concrete Implementation for Microsoft Azure
class AzureProvider : public ICloudProvider {
public:
    void deployServer(string serverName) override {
        cout << "[Azure] Provisioning Virtual Machine (B1s) for: " << serverName << endl;
        cout << "[Azure] Configuring Azure Resource Manager (ARM) templates..." << endl;
    }

    void scaleUp(int additionalInstances) override {
        cout << "[Azure] Adjusting Virtual Machine Scale Sets (VMSS) by +" << additionalInstances << "." << endl;
    }
};

// ৪. Concrete Implementation for Google Cloud (GCP)
class GCPProvider : public ICloudProvider {
public:
    void deployServer(string serverName) override {
        cout << "[GCP] Starting Compute Engine Instance (e2-micro) for: " << serverName << endl;
        cout << "[GCP] Setting up VPC network rules..." << endl;
    }

    void scaleUp(int additionalInstances) override {
        cout << "[GCP] Scaling Managed Instance Groups (MIG) by +" << additionalInstances << "." << endl;
    }
};

// ক্লায়েন্ট (DevOps Tool / CI-CD Pipeline)
void runDeploymentPipeline(ICloudProvider* cloud) {
    cout << "\n--- CI/CD Deployment Started ---" << endl;
    
    cloud->deployServer("Production_Web_Server");
    
    cout << "Traffic spiked! Need to scale up infrastructure..." << endl;
    cloud->scaleUp(3);
    
    cout << "--- Deployment Finished ---" << endl;
}

int main() {
    cout << "--- Abstract Multi-Cloud Manager ---" << endl;

    // ডিপ্লয়মেন্ট AWS-এ
    ICloudProvider* aws = new AWSProvider();
    runDeploymentPipeline(aws);

    // ডিপ্লয়মেন্ট Azure-এ
    ICloudProvider* azure = new AzureProvider();
    runDeploymentPipeline(azure);
    
    // ডিপ্লয়মেন্ট GCP-তে
    ICloudProvider* gcp = new GCPProvider();
    runDeploymentPipeline(gcp);

    delete aws;
    delete azure;
    delete gcp;

    return 0;
}



























/**
 * Topic: Abstract Cloud Service (Multi-Cloud Architecture)
 * File: 13_Abstract_Cloud_Service.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * আধুনিক এন্টারপ্রাইজ সিস্টেমে প্রায়শই "Multi-Cloud" আর্কিটেকচার ব্যবহার করা হয়। 
 * অর্থাৎ একই অ্যাপ্লিকেশন AWS, Azure এবং Google Cloud (GCP) এ ডিপ্লয় করা যেতে পারে। 
 * ক্লাউড প্রোভাইডারগুলোর API ভিন্ন হলেও, আমরা একটি Abstract Interface এর মাধ্যমে 
 * সেগুলোকে ইউনিফর্ম (Uniform) বা একীভূত করে ফেলি।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `ICloudProvider`: সার্ভার ডিপ্লয় এবং স্কেল-আপ করার একটি সাধারণ ইন্টারফেস।
 * ২. Derived Classes (`AWSProvider`, `AzureProvider`, `GCPProvider`): এরা নিজ নিজ 
 *    প্লাটফর্মের স্পেসিফিক কনফিগারেশন এবং লজিকগুলো আড়ালে (Abstracted) রাখে।
 */