#ifndef CUSTOM_STL_STACK_HPP
#define CUSTOM_STL_STACK_HPP

#include "Vector.hpp"

namespace CustomSTL {

template <typename T, class Container = Vector<T>>
class Stack {
private:
    Container c;

public:
    Stack() = default;

    void push(const T& value) {
        c.push_back(value);
    }

    void pop() {
        if (isEmpty()) throw std::out_of_range("Stack is empty");
        // Vector needs a pop_back method. We'll add it.
        c.pop_back();
    }

    const T& top() const {
        if (isEmpty()) throw std::out_of_range("Stack is empty");
        return c.back();
    }

    T& top() {
        if (isEmpty()) throw std::out_of_range("Stack is empty");
        return c.back();
    }

    bool isEmpty() const noexcept {
        return c.isEmpty();
    }

    size_t getSize() const noexcept {
        return c.getSize();
    }

    void swap(Stack& other) noexcept {
        std::swap(c, other.c);
    }
};

} // namespace CustomSTL

#endif // CUSTOM_STL_STACK_HPP
