#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <random>
#include <chrono>

std::mutex mtx;
std::condition_variable cv_send;
std::condition_variable cv_ack;
bool packet_received = false;
bool ack_received = false;
int current_seq = 0;
const double loss_prob = 0.3;

void sender() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    for (int i = 0; i < 5; ++i) {
        std::unique_lock<std::mutex> lock(mtx);
        std::cout << "Sender: Sending packet " << current_seq << std::endl;
        
        double r = dis(gen);
        if (r >= loss_prob) {
            packet_received = true;
            cv_send.notify_one();
            std::cout << "Sender: Packet " << current_seq << " sent successfully" << std::endl;
        } else {
            std::cout << "Sender: Packet " << current_seq << " lost!" << std::endl;
        }

        auto timeout = std::chrono::seconds(2);
        bool success = cv_ack.wait_for(lock, timeout, []{ return ack_received; });
        
        if (success) {
            std::cout << "Sender: Received ACK for packet " << current_seq << std::endl;
            current_seq++;
            ack_received = false;
        } else {
            std::cout << "Sender: Timeout, retransmitting packet " << current_seq << std::endl;
        }
    }
}

void receiver() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    while (current_seq < 5) {
        std::unique_lock<std::mutex> lock(mtx);
        cv_send.wait(lock, []{ return packet_received; });
        packet_received = false;

        std::cout << "Receiver: Received packet " << current_seq << std::endl;
        
        double r = dis(gen);
        if (r >= loss_prob) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            ack_received = true;
            cv_ack.notify_one();
            std::cout << "Receiver: ACK sent for packet " << current_seq << std::endl;
        } else {
            std::cout << "Receiver: ACK lost for packet " << current_seq << std::endl;
        }
    }
}

int main() {
    std::cout << "Stop-and-Wait Protocol Simulation (Loss probability: " << loss_prob * 100 << "%)" << std::endl;
    
    std::thread t_sender(sender);
    std::thread t_receiver(receiver);
    
    t_sender.join();
    t_receiver.join();
    
    std::cout << "Simulation completed." << std::endl;
    return 0;
}