#ifndef CUSTOM_STL_SEARCHING_HPP
#define CUSTOM_STL_SEARCHING_HPP

#include "../DataStructures/Vector.hpp"
#include <cstddef>

namespace CustomSTL {

// Linear Search: O(N) time complexity
// Returns index if found, -1 otherwise.
template <typename T>
int linear_search(const Vector<T>& vec, const T& target) {
    for (size_t i = 0; i < vec.getSize(); ++i) {
        if (vec[i] == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Binary Search: O(log N) time complexity
// Returns index if found, -1 otherwise.
// Note: Requires the vector to be sorted.
template <typename T>
int binary_search(const Vector<T>& vec, const T& target) {
    if (vec.getSize() == 0) return -1;
    
    int left = 0;
    int right = static_cast<int>(vec.getSize()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (vec[mid] == target) {
            return mid;
        }
        if (vec[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return -1;
}

} // namespace CustomSTL

#endif // CUSTOM_STL_SEARCHING_HPP
