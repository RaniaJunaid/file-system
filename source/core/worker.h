#ifndef WORKER_H
#define WORKER_H

#include "fifo_queue.h"
#include <thread>
#include <functional>
#include <atomic>

template<typename Request>
class Worker {
private:
    FIFOQueue<Request>& queue_;
    std::function<void(const Request&)> process_callback_;
    std::atomic<bool> running_;
    std::thread worker_thread_;

    void run();

public:
    Worker(FIFOQueue<Request>& q, std::function<void(const Request&)> cb);
    ~Worker();
};

#include "worker.cpp"

#endif 