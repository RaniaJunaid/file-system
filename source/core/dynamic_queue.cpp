#ifndef DYNAMIC_QUEUE_CPP
#define DYNAMIC_QUEUE_CPP

#include "dynamic_queue.h"

template<typename T>
void DynamicQueue<T>::enqueue(const T& value) {
    arr.push_back(value);
}

template<typename T>
bool DynamicQueue<T>::try_enqueue(const T& value) {
    arr.push_back(value);
    return true;
}

template<typename T>
T DynamicQueue<T>::dequeue() {
    if (arr.empty()) {
        cout << "queue is empty" << endl;
        return T{};
    }
    T val = arr.front();
    arr.erase(arr.begin());
    return val;
}

template<typename T>
bool DynamicQueue<T>::try_dequeue(T& out) {
    if (arr.empty()) return false;
    out = arr.front();
    arr.erase(arr.begin());
    return true;
}

template<typename T>
size_t DynamicQueue<T>::size() const {
    return arr.size();
}

template<typename T>
bool DynamicQueue<T>::empty() const {
    return arr.empty();
}

template<typename T>
size_t DynamicQueue<T>::capacity() const {
    return arr.capacity();
}



#endif 