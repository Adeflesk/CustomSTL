#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/Vector.hpp"
#include "../include/Algorithms/Sorting.hpp"

// Helper to check if vector is sorted
template <typename T>
bool is_sorted(const CustomSTL::Vector<T>& vec) {
    if (vec.getSize() <= 1) return true;
    for (size_t i = 1; i < vec.getSize(); ++i) {
        if (vec[i] < vec[i - 1]) return false;
    }
    return true;
}

TEST_CASE("Bubble Sort", "[sort][bubble]") {
    CustomSTL::Vector<int> vec;
    vec.push_back(5);
    vec.push_back(2);
    vec.push_back(9);
    vec.push_back(1);
    vec.push_back(5);

    SECTION("Sorts unsorted array") {
        CustomSTL::bubble_sort(vec);
        REQUIRE(is_sorted(vec));
        REQUIRE(vec.getSize() == 5);
        REQUIRE(vec[0] == 1);
        REQUIRE(vec[4] == 9);
    }

    SECTION("Sorts already sorted array") {
        CustomSTL::Vector<int> sortedVec;
        sortedVec.push_back(1);
        sortedVec.push_back(2);
        sortedVec.push_back(3);
        CustomSTL::bubble_sort(sortedVec);
        REQUIRE(is_sorted(sortedVec));
    }

    SECTION("Sorts empty array") {
        CustomSTL::Vector<int> empty;
        CustomSTL::bubble_sort(empty);
        REQUIRE(is_sorted(empty));
    }
}

TEST_CASE("Insertion Sort", "[sort][insertion]") {
    CustomSTL::Vector<int> vec;
    vec.push_back(5);
    vec.push_back(2);
    vec.push_back(9);
    vec.push_back(1);
    vec.push_back(5);

    SECTION("Sorts unsorted array") {
        CustomSTL::insertion_sort(vec);
        REQUIRE(is_sorted(vec));
    }
}

TEST_CASE("Selection Sort", "[sort][selection]") {
    CustomSTL::Vector<int> vec;
    vec.push_back(5);
    vec.push_back(2);
    vec.push_back(9);
    vec.push_back(1);
    vec.push_back(5);

    SECTION("Sorts unsorted array") {
        CustomSTL::selection_sort(vec);
        REQUIRE(is_sorted(vec));
    }
}

TEST_CASE("Merge Sort", "[sort][merge]") {
    CustomSTL::Vector<int> vec;
    vec.push_back(5); vec.push_back(2); vec.push_back(9); vec.push_back(1); vec.push_back(5);

    SECTION("Sorts unsorted array") {
        CustomSTL::merge_sort(vec);
        REQUIRE(is_sorted(vec));
    }
}

TEST_CASE("Quick Sort", "[sort][quick]") {
    CustomSTL::Vector<int> vec;
    vec.push_back(5); vec.push_back(2); vec.push_back(9); vec.push_back(1); vec.push_back(5);

    SECTION("Sorts unsorted array") {
        CustomSTL::quick_sort(vec);
        REQUIRE(is_sorted(vec));
    }
}
