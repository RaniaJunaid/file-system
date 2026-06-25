#ifndef DYNAMIC_QUEUE_H
#define DYNAMIC_QUEUE_H

#include <vector>
#include <iostream>

using namespace std;

template<typename T>
class IQueue {
public:
    virtual void enqueue(const T& value) = 0;
    virtual bool try_enqueue(const T& value) = 0;
    virtual T dequeue() = 0;
    virtual bool try_dequeue(T& out) = 0;
    virtual size_t size() const = 0;
    virtual bool empty() const = 0;
    virtual size_t capacity() const = 0;
    virtual ~IQueue() {}
};

template<typename T>
class DynamicQueue : public IQueue<T> {
private:
    vector<T> arr;

public:
    DynamicQueue() = default;
    void enqueue(const T& value) override;
    bool try_enqueue(const T& value) override;
    T dequeue() override;
    bool try_dequeue(T& out) override;
    size_t size() const override;
    bool empty() const override;
    size_t capacity() const override;
    ~DynamicQueue() = default;
};

#include "dynamic_queue.cpp"

#endif 