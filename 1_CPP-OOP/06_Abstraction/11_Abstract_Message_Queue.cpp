#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Message Queue Interface
class IMessageQueue {
public:
    virtual void publish(string topic, string message) = 0;
    virtual void consume(string topic) = 0;
    virtual ~IMessageQueue() {}
};

// ২. Concrete Implementation for RabbitMQ
class RabbitMQ : public IMessageQueue {
public:
    void publish(string topic, string message) override {
        cout << "[RabbitMQ] Routing message to Exchange -> Queue: '" << topic << "'" << endl;
        cout << "  -> Message Payload: " << message << endl;
    }

    void consume(string topic) override {
        cout << "[RabbitMQ] Listening to Queue: '" << topic << "' for incoming AMQP messages..." << endl;
    }
};

// ৩. Concrete Implementation for Apache Kafka
class Kafka : public IMessageQueue {
public:
    void publish(string topic, string message) override {
        cout << "[Kafka] Appending message to Partition log of Topic: '" << topic << "'" << endl;
        cout << "  -> Message Payload: " << message << endl;
    }

    void consume(string topic) override {
        cout << "[Kafka] Polling Topic: '" << topic << "' based on Consumer Group Offset..." << endl;
    }
};

// ক্লায়েন্ট অ্যাপ্লিকেশন (Microservice)
void processOrderEvents(IMessageQueue* mq) {
    cout << "\n--- Order Processing Microservice ---" << endl;
    
    // পাবলিশিং ইভেন্ট
    mq->publish("orders_topic", "{ orderId: 101, status: 'CREATED' }");
    
    // কনজিউমিং ইভেন্ট
    mq->consume("payments_topic");
}

int main() {
    cout << "--- Abstract Message Broker System ---" << endl;

    // RabbitMQ ব্রোকার ব্যবহার করে রান করানো
    IMessageQueue* rabbitmq = new RabbitMQ();
    cout << "\nStarting Service with RabbitMQ:" << endl;
    processOrderEvents(rabbitmq);
    
    // Kafka ব্রোকার ব্যবহার করে রান করানো
    IMessageQueue* kafka = new Kafka();
    cout << "\nStarting Service with Apache Kafka:" << endl;
    processOrderEvents(kafka);

    delete rabbitmq;
    delete kafka;

    return 0;
}





























/**
 * Topic: Abstract Message Queue (Kafka vs RabbitMQ)
 * File: 11_Abstract_Message_Queue.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * মাইক্রোসার্ভিস আর্কিটেকচারে সার্ভিসগুলো নিজেদের মধ্যে ডেটা আদান-প্রদান করতে মেসেজ কিউ 
 * (Message Queue) ব্যবহার করে। এটি অ্যাবস্ট্রাক্ট রাখলে ভবিষ্যতে RabbitMQ থেকে Kafka-তে 
 * সহজেই সুইচ করা যায়।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IMessageQueue`: মেসেজ পাবলিশ (Publish) এবং কনজিউম (Consume) করার 
 *    স্ট্যান্ডার্ড ইন্টারফেস।
 * ২. Derived Classes (`RabbitMQ`, `Kafka`): নিজস্ব ব্রোকার প্রোটোকল ও পার্টিশন লজিক 
 *    অ্যাবস্ট্রাক্ট করে রাখে।
 */
