#ifndef CUSTOM_STL_VECTOR_HPP
#define CUSTOM_STL_VECTOR_HPP

#include <stdexcept>
#include <cstddef>
#include <utility>
#include <new>

#include <cassert>

namespace CustomSTL {

template <typename T> class Vector {
private:
  T *data;         // Pointer to raw uninitialized storage
  size_t capacity; // Maximum number of elements the current memory can hold
  size_t size;     // Current number of elements stored in the vector

  // Helper function to double the capacity when the array is full.
  // Uses placement-new so only `size` live elements are constructed.
  void grow() {
    size_t newCapacity = (capacity == 0) ? 1 : capacity * 2;
    T *newData = static_cast<T*>(::operator new(sizeof(T) * newCapacity));

    for (size_t i = 0; i < size; ++i) {
      new (&newData[i]) T(std::move(data[i]));
      data[i].~T();
    }

    ::operator delete(data);
    data = newData;
    capacity = newCapacity;
  }

public:
  Vector() : data(nullptr), capacity(0), size(0) {}

  ~Vector() {
    for (size_t i = 0; i < size; ++i) {
      data[i].~T();
    }
    ::operator delete(data);
  }

  // Copy Constructor (Deep Copy) — only constructs `size` elements.
  Vector(const Vector& other) : capacity(other.size), size(other.size) {
    if (size > 0) {
      data = static_cast<T*>(::operator new(sizeof(T) * capacity));
      for (size_t i = 0; i < size; ++i) {
        new (&data[i]) T(other.data[i]);
      }
    } else {
      data = nullptr;
    }
  }

  // Copy Assignment — exception-safe via copy-and-swap.
  Vector& operator=(const Vector& other) {
    if (this != &other) {
      Vector tmp(other);
      swap(tmp);
    }
    return *this;
  }

  // Move Constructor
  Vector(Vector&& other) noexcept : data(other.data), capacity(other.capacity), size(other.size) {
    other.data = nullptr;
    other.capacity = 0;
    other.size = 0;
  }

  // Move Assignment
  Vector& operator=(Vector&& other) noexcept {
    if (this != &other) {
      for (size_t i = 0; i < size; ++i) data[i].~T();
      ::operator delete(data);
      data = other.data;
      capacity = other.capacity;
      size = other.size;
      other.data = nullptr;
      other.capacity = 0;
      other.size = 0;
    }
    return *this;
  }

  void swap(Vector& other) noexcept {
    std::swap(data, other.data);
    std::swap(capacity, other.capacity);
    std::swap(size, other.size);
  }

  // push_back uses placement-new into uninitialized storage.
  void push_back(const T &value) {
    if (size == capacity) {
      grow();
    }
    new (&data[size]) T(value);
    size++;
  }

  void push_back(T &&value) {
    if (size == capacity) {
      grow();
    }
    new (&data[size]) T(std::move(value));
    size++;
  }

  void pop_back() {
    if (isEmpty()) throw std::out_of_range("Vector is empty");
    size--;
    data[size].~T();
  }

    void clear() noexcept {
        for (size_t i = 0; i < size; ++i) {
            data[i].~T();
        }
        size = 0;
    }

    // Reduce capacity to fit current size
    void shrink_to_fit() {
        if (capacity == size) return;
        if (size == 0) {
            ::operator delete(data);
            data = nullptr;
            capacity = 0;
            return;
        }
        T* newData = static_cast<T*>(::operator new(sizeof(T) * size));
        for (size_t i = 0; i < size; ++i) {
            new (newData + i) T(std::move(data[i]));
            data[i].~T();
        }
        ::operator delete(data);
        data = newData;
        capacity = size;
    }

  // Access elements with bounds checking
  T &at(size_t index) {
    if (index >= size) {
      throw std::out_of_range("Index out of bounds!");
    }
    return data[index];
  }

  const T &at(size_t index) const {
    if (index >= size) {
      throw std::out_of_range("Index out of bounds!");
    }
    return data[index];
  }

  // Overload [] operator for standard array-like access
    T &operator[](size_t index) {
#if defined(CUSTOMSTL_DEBUG) || defined(CUSTOMSTL_BOUNDS_CHECK)
        assert(index < size && "Vector: index out of bounds");
#endif
        return data[index];
    }

    const T &operator[](size_t index) const {
#if defined(CUSTOMSTL_DEBUG) || defined(CUSTOMSTL_BOUNDS_CHECK)
        assert(index < size && "Vector: index out of bounds");
#endif
        return data[index];
    }

  // Getters
    constexpr size_t getSize() const noexcept { return size; }
    constexpr size_t getCapacity() const noexcept { return capacity; }
    constexpr bool isEmpty() const noexcept { return size == 0; }

  T& back() {
    if (isEmpty()) throw std::out_of_range("Vector is empty");
    return data[size - 1];
  }

  const T& back() const {
    if (isEmpty()) throw std::out_of_range("Vector is empty");
    return data[size - 1];
  }

  // Iterator support — enables range-based for loops
  T* begin() noexcept { return data; }
  T* end() noexcept { return data + size; }
  const T* begin() const noexcept { return data; }
  const T* end() const noexcept { return data + size; }
};

} // namespace CustomSTL

#endif // CUSTOM_STL_VECTOR_HPP