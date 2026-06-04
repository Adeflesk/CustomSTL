#ifndef CUSTOM_STL_QUEUE_HPP
#define CUSTOM_STL_QUEUE_HPP

#include "SinglyLinkedList.hpp"

namespace CustomSTL {

template <typename T, class Container = SinglyLinkedList<T>>
class Queue {
private:
    Container c;

public:
    Queue() = default;

    void push(const T& value) {
        c.push_back(value);
    }

    void pop() {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        c.pop_front();
    }

    const T& front() const {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        return c.front();
    }

    T& front() {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        return c.front();
    }

    bool isEmpty() const noexcept {
        return c.isEmpty();
    }

    size_t getSize() const noexcept {
        return c.getSize();
    }

    void swap(Queue& other) noexcept {
        std::swap(c, other.c);
    }

};

} // namespace CustomSTL

#endif // CUSTOM_STL_QUEUE_HPP
