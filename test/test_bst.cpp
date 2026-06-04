#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/BST.hpp"

TEST_CASE("BST basic operations", "[bst]") {
    CustomSTL::BST<int, std::string> bst;

    SECTION("Initial state is empty") {
        REQUIRE(bst.getSize() == 0);
        REQUIRE(bst.isEmpty() == true);
    }

    SECTION("Insert and Search") {
        bst.insert(10, "Ten");
        bst.insert(5, "Five");
        bst.insert(15, "Fifteen");

        REQUIRE(bst.getSize() == 3);
        REQUIRE(bst.search(10) == "Ten");
        REQUIRE(bst.search(5) == "Five");
        REQUIRE(bst.search(15) == "Fifteen");
    }

    SECTION("Update existing key") {
        bst.insert(10, "Ten");
        bst.insert(10, "Diez");
        REQUIRE(bst.getSize() == 1);
        REQUIRE(bst.search(10) == "Diez");
    }
    
    SECTION("Search missing key") {
        REQUIRE_THROWS_AS(bst.search(42), std::out_of_range);
    }

    SECTION("Remove leaf node") {
        bst.insert(10, "Ten");
        bst.insert(5, "Five");
        bst.insert(15, "Fifteen");
        
        bst.remove(5);
        REQUIRE(bst.getSize() == 2);
        REQUIRE_THROWS_AS(bst.search(5), std::out_of_range);
        REQUIRE(bst.search(10) == "Ten");
    }
    
    SECTION("Remove node with one child") {
        bst.insert(10, "Ten");
        bst.insert(5, "Five");
        bst.insert(2, "Two"); // 5 has one child (2)
        
        bst.remove(5);
        REQUIRE(bst.getSize() == 2);
        REQUIRE_THROWS_AS(bst.search(5), std::out_of_range);
        REQUIRE(bst.search(2) == "Two");
    }

    SECTION("Remove node with two children") {
        bst.insert(10, "Ten");
        bst.insert(5, "Five");
        bst.insert(15, "Fifteen");
        bst.insert(12, "Twelve");
        bst.insert(17, "Seventeen");
        
        // 15 has two children (12 and 17)
        bst.remove(15);
        REQUIRE(bst.getSize() == 4);
        REQUIRE_THROWS_AS(bst.search(15), std::out_of_range);
        REQUIRE(bst.search(12) == "Twelve");
        REQUIRE(bst.search(17) == "Seventeen");
    }

    SECTION("Clear tree") {
        bst.insert(10, "A");
        bst.insert(5, "B");
        bst.insert(15, "C");
        bst.clear();
        REQUIRE(bst.getSize() == 0);
        REQUIRE(bst.isEmpty() == true);
    }
}
