#ifndef FIFO_QUEUE_CPP
#define FIFO_QUEUE_CPP

#include "fifo_queue.h"

template<typename T>
void FIFOQueue<T>::push(const T& item) {
    {
        std::lock_guard<std::mutex> lock(mtx_);
        queue_.enqueue(item);
    }
    cv_.notify_one();
}

template<typename T>
T FIFOQueue<T>::pop() {
    std::unique_lock<std::mutex> lock(mtx_);
    cv_.wait(lock, [this] { return !queue_.empty(); });
    T item = queue_.dequeue();
    return item;
}

template<typename T>
std::optional<T> FIFOQueue<T>::try_pop() {
    std::lock_guard<std::mutex> lock(mtx_);
    if (queue_.empty()) return std::nullopt;
    T item = queue_.dequeue();
    return item;
}

template<typename T>
size_t FIFOQueue<T>::size() const {
    std::lock_guard<std::mutex> lock(mtx_);
    return queue_.size();
}

template<typename T>
bool FIFOQueue<T>::empty() const {
    std::lock_guard<std::mutex> lock(mtx_);
    return queue_.empty();
}

#endif 