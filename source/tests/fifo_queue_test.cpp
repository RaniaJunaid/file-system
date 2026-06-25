#include "fifo_queue.h"
#include "worker.h"
#include <iostream>
#include <thread>
#include <vector>
#include <chrono>

struct Request {
    int id;
    std::string msg;
};

int main() {
    FIFOQueue<Request> queue;

    // Worker prints request in order
    Worker<Request> worker(queue, [](const Request& req) {
        if (req.msg.empty()) return; // skip dummy
        std::cout << "[WORKER] Processing request " << req.id
                  << ": " << req.msg << "\n";
    });

    // Simulate 5 client threads pushing requests
    std::vector<std::thread> clients;
    for (int i = 0; i < 5; ++i) {
        clients.emplace_back([i, &queue] {
            for (int j = 0; j < 3; ++j) {
                Request req{i*3+j, "Message from client " + std::to_string(i)};
                queue.push(req);
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        });
    }

    for (auto& t : clients) t.join();
    std::this_thread::sleep_for(std::chrono::seconds(1)); // let worker finish
}
