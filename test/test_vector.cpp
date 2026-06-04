#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/Vector.hpp"

TEST_CASE("Vector basic operations", "[vector]") {
    CustomSTL::Vector<int> vec;

    SECTION("Initial state is empty") {
        REQUIRE(vec.getSize() == 0);
        REQUIRE(vec.getCapacity() == 0);
    }

    SECTION("Push back elements") {
        vec.push_back(1);
        vec.push_back(2);
        vec.push_back(3);

        REQUIRE(vec.getSize() == 3);
        REQUIRE(vec.getCapacity() >= 3);
        REQUIRE(vec[0] == 1);
        REQUIRE(vec[1] == 2);
        REQUIRE(vec[2] == 3);
    }

    SECTION("Out of bounds access throws exception") {
        vec.push_back(10);
        REQUIRE_THROWS_AS(vec.at(1), std::out_of_range);
        REQUIRE(vec.at(0) == 10);
    }
}
