#ifndef FIFO_QUEUE_H
#define FIFO_QUEUE_H

#include <mutex>
#include <condition_variable>
#include <optional>
#include "dynamic_queue.h" 

template<typename T>
class FIFOQueue {
private:
    DynamicQueue<T> queue_;
    mutable std::mutex mtx_;
    std::condition_variable cv_;

public:
    FIFOQueue() = default;

    void push(const T& item);

    T pop();

    std::optional<T> try_pop();

    size_t size() const;
    bool empty() const;
};

#include "fifo_queue.cpp"

#endif 