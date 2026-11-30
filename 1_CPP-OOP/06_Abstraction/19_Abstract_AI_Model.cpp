#include <iostream>
#include <string>

using namespace std;

// ১. Abstract AI Model Interface
class IAIModel {
public:
    virtual void train(string datasetPath, int epochs) = 0;
    virtual string predict(string inputData) = 0;
    virtual ~IAIModel() {}
};

// ২. Concrete Implementation for TensorFlow
class TensorFlowModel : public IAIModel {
public:
    void train(string datasetPath, int epochs) override {
        cout << "[TensorFlow] Building Static Computation Graph..." << endl;
        cout << "[TensorFlow] Loading dataset from: " << datasetPath << endl;
        cout << "[TensorFlow] Training across " << epochs << " epochs using Adam Optimizer." << endl;
    }

    string predict(string inputData) override {
        cout << "[TensorFlow] Executing Session to predict on: " << inputData << endl;
        return "98.5% Probability: Cat";
    }
};

// ৩. Concrete Implementation for PyTorch
class PyTorchModel : public IAIModel {
public:
    void train(string datasetPath, int epochs) override {
        cout << "[PyTorch] Initializing Dynamic Autograd Graph..." << endl;
        cout << "[PyTorch] Loading dataset from: " << datasetPath << endl;
        cout << "[PyTorch] Training across " << epochs << " epochs using SGD Optimizer." << endl;
    }

    string predict(string inputData) override {
        cout << "[PyTorch] Forward passing tensor data: " << inputData << endl;
        return "96.2% Probability: Dog";
    }
};

// ক্লায়েন্ট ফাংশন (AI Application)
void executeMachineLearningPipeline(IAIModel* model) {
    cout << "\n--- Starting Machine Learning Pipeline ---" << endl;
    
    // অ্যাপ্লিকেশন জানে না এটি কোন ইঞ্জিন, শুধু কমান্ড পাঠায়
    model->train("./data/images_dataset.csv", 100);
    
    cout << "\n--- Testing Model Prediction ---" << endl;
    string result = model->predict("[Image Array Data]");
    cout << "AI Engine Output: " << result << endl;
}

int main() {
    cout << "--- Abstract AI / ML Engineering System ---" << endl;

    // প্রোডাকশনের জন্য TensorFlow মডেল
    cout << "\n[Deploying TensorFlow Backend]" << endl;
    IAIModel* tfModel = new TensorFlowModel();
    executeMachineLearningPipeline(tfModel);

    // রিসার্চ বা কাস্টমাইজেশনের জন্য PyTorch মডেল
    cout << "\n[Deploying PyTorch Backend]" << endl;
    IAIModel* ptModel = new PyTorchModel();
    executeMachineLearningPipeline(ptModel);

    delete tfModel;
    delete ptModel;

    return 0;
}






















/**
 * Topic: Abstract AI Model Pipeline (TensorFlow vs PyTorch)
 * File: 19_Abstract_AI_Model.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * মেশিন লার্নিং (Machine Learning) বা AI ডেভেলপমেন্টে মডেল ট্রেনিং করা একটি অত্যন্ত 
 * ম্যাথমেটিক্যালি জটিল কাজ (যেমন ব্যাক-প্রোপাগেশন, গ্রেডিয়েন্ট ডিসেন্ট)। আমরা যখন কোড লিখি, 
 * তখন আন্ডারলাইং ইঞ্জিন (TensorFlow বা PyTorch) এই জটিল ক্যালকুলেশনগুলো আমাদের থেকে 
 * অ্যাবস্ট্রাক্ট বা লুকিয়ে রাখে।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IAIModel`: মডেল ট্রেইন (train) এবং প্রেডিক্ট (predict) করার অ্যাবস্ট্রাক্ট ইন্টারফেস।
 * ২. Derived Classes (`TensorFlowModel`, `PyTorchModel`): এরা নিজস্ব ডিপ লার্নিং (Deep Learning) 
 *    লজিক এবং GPU এক্সিলারেশন ইমপ্লিমেন্ট করে।
 */