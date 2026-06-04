#ifndef CUSTOM_STL_SORTING_HPP
#define CUSTOM_STL_SORTING_HPP

#include "../DataStructures/Vector.hpp"
#include <cstddef>
#include <utility>

namespace CustomSTL {

// Bubble Sort: O(N^2) time, O(1) space
template <typename T>
void bubble_sort(Vector<T>& vec) {
    size_t n = vec.getSize();
    if (n <= 1) return;
    
    bool swapped;
    for (size_t i = 0; i < n - 1; ++i) {
        swapped = false;
        for (size_t j = 0; j < n - i - 1; ++j) {
            if (vec[j] > vec[j + 1]) {
                std::swap(vec[j], vec[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break; // Optimized early exit
    }
}

// Insertion Sort: O(N^2) time, O(1) space
template <typename T>
void insertion_sort(Vector<T>& vec) {
    size_t n = vec.getSize();
    if (n <= 1) return;

    for (size_t i = 1; i < n; ++i) {
        T key = vec[i];
        int j = static_cast<int>(i) - 1;
        
        while (j >= 0 && vec[j] > key) {
            vec[j + 1] = vec[j];
            j--;
        }
        vec[j + 1] = key;
    }
}

// Selection Sort: O(N^2) time, O(1) space
template <typename T>
void selection_sort(Vector<T>& vec) {
    size_t n = vec.getSize();
    if (n <= 1) return;

    for (size_t i = 0; i < n - 1; ++i) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (vec[j] < vec[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            std::swap(vec[i], vec[min_idx]);
        }
    }
}

} // namespace CustomSTL

// Merge Sort Helpers
namespace CustomSTL {
namespace detail {
    template <typename T>
    void merge(Vector<T>& vec, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        Vector<T> L;
        Vector<T> R;
        for (int i = 0; i < n1; i++) L.push_back(vec[left + i]);
        for (int j = 0; j < n2; j++) R.push_back(vec[mid + 1 + j]);

        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2) {
            if (L[i] <= R[j]) {
                vec[k] = L[i];
                i++;
            } else {
                vec[k] = R[j];
                j++;
            }
            k++;
        }

        while (i < n1) {
            vec[k] = L[i];
            i++;
            k++;
        }
        while (j < n2) {
            vec[k] = R[j];
            j++;
            k++;
        }
    }

    template <typename T>
    void merge_sort_impl(Vector<T>& vec, int left, int right) {
        if (left >= right) return;
        int mid = left + (right - left) / 2;
        merge_sort_impl(vec, left, mid);
        merge_sort_impl(vec, mid + 1, right);
        merge(vec, left, mid, right);
    }
    
    template <typename T>
    int partition(Vector<T>& vec, int low, int high) {
        // Median-of-three pivot selection to avoid O(N^2) on sorted input
        int mid = low + (high - low) / 2;
        if (vec[mid] < vec[low]) std::swap(vec[low], vec[mid]);
        if (vec[high] < vec[low]) std::swap(vec[low], vec[high]);
        if (vec[mid] < vec[high]) std::swap(vec[mid], vec[high]);
        T pivot = vec[high];

        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
            if (vec[j] < pivot) {
                i++;
                std::swap(vec[i], vec[j]);
            }
        }
        std::swap(vec[i + 1], vec[high]);
        return (i + 1);
    }

    template <typename T>
    void quick_sort_impl(Vector<T>& vec, int low, int high) {
        if (low < high) {
            int pi = partition(vec, low, high);
            quick_sort_impl(vec, low, pi - 1);
            quick_sort_impl(vec, pi + 1, high);
        }
    }
} // namespace detail

template <typename T>
void merge_sort(Vector<T>& vec) {
    if (vec.getSize() <= 1) return;
    detail::merge_sort_impl(vec, 0, static_cast<int>(vec.getSize()) - 1);
}

template <typename T>
void quick_sort(Vector<T>& vec) {
    if (vec.getSize() <= 1) return;
    detail::quick_sort_impl(vec, 0, static_cast<int>(vec.getSize()) - 1);
}

} // namespace CustomSTL

#endif // CUSTOM_STL_SORTING_HPP
