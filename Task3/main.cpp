#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <random>
#include <chrono>
#include <queue>

std::mutex mtx;
std::condition_variable cv;
const int WINDOW_SIZE = 4;
const double LOSS_PROB = 0.2;

int send_base = 0;
int next_seq_num = 0;
int recv_base = 0;
int ack_expected = 0;
std::queue<int> recv_buffer;
bool running = true;
int total_packets = 10;

void sender() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    while (send_base < total_packets) {
        std::unique_lock<std::mutex> lock(mtx);
        while (next_seq_num < send_base + WINDOW_SIZE && next_seq_num < total_packets) {
            double r = dis(gen);
            if (r >= LOSS_PROB) {
                std::cout << "Sender: Packet " << next_seq_num << " sent" << std::endl;
                next_seq_num++;
            } else {
                std::cout << "Sender: Packet " << next_seq_num << " lost" << std::endl;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }
        cv.wait(lock);
    }
}

void receiver() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    while (recv_base < total_packets) {
        std::unique_lock<std::mutex> lock(mtx);
        int expected = recv_base;
        if (expected < next_seq_num) {
            double r = dis(gen);
            if (r >= LOSS_PROB) {
                recv_buffer.push(expected);
                std::cout << "Receiver: Packet " << expected << " received, ACK sent" << std::endl;
                ack_expected = expected + 1;
                cv.notify_one();
            } else {
                std::cout << "Receiver: Packet " << expected << " ACK lost" << std::endl;
            }
        }
        while (!recv_buffer.empty() && recv_buffer.front() == recv_base) {
            recv_buffer.pop();
            recv_base++;
        }
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
    }
}

void monitor() {
    while (running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::unique_lock<std::mutex> lock(mtx);
        
        int sent_acked = send_base;
        int sent_unacked = next_seq_num - send_base;
        int allowed_not_sent = (send_base + WINDOW_SIZE - next_seq_num) > 0 ? (send_base + WINDOW_SIZE - next_seq_num) : 0;
        int not_allowed = total_packets - (send_base + WINDOW_SIZE) > 0 ? total_packets - (send_base + WINDOW_SIZE) : 0;
        int ack_delivered = recv_base;
        int allowed_recv = WINDOW_SIZE - recv_buffer.size();
        int not_allowed_recv = total_packets - recv_base - WINDOW_SIZE > 0 ? total_packets - recv_base - WINDOW_SIZE : 0;
        
        int advertised_window = WINDOW_SIZE;
        int available_window = WINDOW_SIZE - sent_unacked;
        
        std::cout << "\n=== Window Status ===" << std::endl;
        std::cout << "Sender:" << std::endl;
        std::cout << "  Sent & ACKed: " << sent_acked << std::endl;
        std::cout << "  Sent & UnACKed: " << sent_unacked << std::endl;
        std::cout << "  Allowed & Not Sent: " << allowed_not_sent << std::endl;
        std::cout << "  Not Allowed: " << not_allowed << std::endl;
        std::cout << "Receiver:" << std::endl;
        std::cout << "  ACKed & Delivered: " << ack_delivered << std::endl;
        std::cout << "  Allowed to Receive: " << allowed_recv << std::endl;
        std::cout << "  Not Allowed to Receive: " << not_allowed_recv << std::endl;
        std::cout << "Window Sizes:" << std::endl;
        std::cout << "  Advertised Window: " << advertised_window << std::endl;
        std::cout << "  Available Window: " << available_window << std::endl;
        std::cout << "=====================\n" << std::endl;
        
        if (send_base >= total_packets && recv_base >= total_packets) {
            running = false;
        }
    }
}

int main() {
    std::cout << "Sliding Window Protocol Simulation (Window Size: " << WINDOW_SIZE << ", Loss Probability: " << LOSS_PROB * 100 << "%)" << std::endl;
    
    std::thread t_sender(sender);
    std::thread t_receiver(receiver);
    std::thread t_monitor(monitor);
    
    t_sender.join();
    t_receiver.join();
    t_monitor.join();
    
    std::cout << "Simulation completed." << std::endl;
    return 0;
}