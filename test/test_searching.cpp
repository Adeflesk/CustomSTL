#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/Vector.hpp"
#include "../include/Algorithms/Searching.hpp"

TEST_CASE("Linear Search", "[search][linear]") {
    CustomSTL::Vector<int> vec;
    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);
    vec.push_back(40);

    SECTION("Find existing elements") {
        REQUIRE(CustomSTL::linear_search(vec, 10) == 0);
        REQUIRE(CustomSTL::linear_search(vec, 30) == 2);
        REQUIRE(CustomSTL::linear_search(vec, 40) == 3);
    }

    SECTION("Element not found") {
        REQUIRE(CustomSTL::linear_search(vec, 100) == -1);
    }

    SECTION("Empty vector") {
        CustomSTL::Vector<int> emptyVec;
        REQUIRE(CustomSTL::linear_search(emptyVec, 10) == -1);
    }
}

TEST_CASE("Binary Search", "[search][binary]") {
    CustomSTL::Vector<int> vec;
    // Binary search requires sorted array
    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);
    vec.push_back(40);
    vec.push_back(50);

    SECTION("Find existing elements") {
        REQUIRE(CustomSTL::binary_search(vec, 10) == 0);
        REQUIRE(CustomSTL::binary_search(vec, 30) == 2);
        REQUIRE(CustomSTL::binary_search(vec, 50) == 4);
    }

    SECTION("Element not found") {
        REQUIRE(CustomSTL::binary_search(vec, 25) == -1);
        REQUIRE(CustomSTL::binary_search(vec, 100) == -1);
        REQUIRE(CustomSTL::binary_search(vec, 5) == -1);
    }

    SECTION("Empty vector") {
        CustomSTL::Vector<int> emptyVec;
        REQUIRE(CustomSTL::binary_search(emptyVec, 10) == -1);
    }
}
