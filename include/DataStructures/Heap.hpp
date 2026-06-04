#ifndef CUSTOM_STL_HEAP_HPP
#define CUSTOM_STL_HEAP_HPP

#include <stdexcept>
#include <functional>
#include <utility>
#include "Vector.hpp"

namespace CustomSTL {

template <typename T, typename Compare = std::less<T>>
class Heap {
private:
    Vector<T> data;
    Compare comp;

    size_t parent(size_t index) const { return (index - 1) / 2; }
    size_t leftChild(size_t index) const { return 2 * index + 1; }
    size_t rightChild(size_t index) const { return 2 * index + 2; }

    void heapifyUp(size_t index) {
        while (index > 0 && comp(data[parent(index)], data[index])) {
            std::swap(data[parent(index)], data[index]);
            index = parent(index);
        }
    }

    void heapifyDown(size_t index) {
        size_t size = data.getSize();
        while (leftChild(index) < size) {
            size_t left = leftChild(index);
            size_t right = rightChild(index);
            size_t extreme = left;

            if (right < size && comp(data[left], data[right])) {
                extreme = right;
            }

            if (!comp(data[index], data[extreme])) {
                break;
            }

            std::swap(data[index], data[extreme]);
            index = extreme;
        }
    }

public:
    Heap() = default;

    void push(const T& value) {
        data.push_back(value);
        heapifyUp(data.getSize() - 1);
    }

    void pop() {
        if (isEmpty()) throw std::out_of_range("Heap is empty");
        data[0] = data[data.getSize() - 1];
        data.pop_back();
        if (!isEmpty()) {
            heapifyDown(0);
        }
    }

    const T& peek() const {
        if (isEmpty()) throw std::out_of_range("Heap is empty");
        return data[0];
    }

    /**
     * Returns the number of elements in the heap.
     * Note: after push/pop operations that cause reallocation, any stored pointers/references to heap elements become invalid.
     */
    constexpr size_t getSize() const noexcept { return data.getSize(); }
    /** Returns true if the heap is empty. */
    constexpr bool isEmpty() const noexcept { return data.isEmpty(); }
    
    /** Clears the heap without deallocating underlying storage. */
    void clear() noexcept { data.clear(); }
};

} // namespace CustomSTL

#endif // CUSTOM_STL_HEAP_HPP
