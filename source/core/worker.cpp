#ifndef WORKER_CPP
#define WORKER_CPP

#include "worker.h"

template<typename Request>
void Worker<Request>::run() {
    while (running_) {
        Request req = queue_.pop();
        if (!running_) break;
        if (process_callback_) process_callback_(req);
    }
}

template<typename Request>
Worker<Request>::Worker(FIFOQueue<Request>& q, std::function<void(const Request&)> cb)
    : queue_(q),          
      process_callback_(cb), 
      running_(true),      
      worker_thread_()     
{
    worker_thread_ = std::thread(&Worker::run, this);
}

template<typename Request>
Worker<Request>::~Worker() {
    running_ = false;
    queue_.push(Request{});
    if (worker_thread_.joinable()) worker_thread_.join();
}

#endif 