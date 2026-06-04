#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/HashTable.hpp"
#include <string>

TEST_CASE("HashTable basic operations", "[hashtable]") {
    CustomSTL::HashTable<std::string, int> ht;

    SECTION("Initial state is empty") {
        REQUIRE(ht.getSize() == 0);
        REQUIRE(ht.isEmpty() == true);
    }

    SECTION("Insert and Get") {
        ht.insert("Alice", 25);
        ht.insert("Bob", 30);
        ht.insert("Charlie", 35);

        REQUIRE(ht.getSize() == 3);
        REQUIRE(ht.contains("Alice") == true);
        REQUIRE(ht.get("Alice") == 25);
        REQUIRE(ht.get("Bob") == 30);
        REQUIRE(ht.get("Charlie") == 35);
    }

    SECTION("Update existing key") {
        ht.insert("Alice", 25);
        ht.insert("Alice", 26);
        REQUIRE(ht.getSize() == 1);
        REQUIRE(ht.get("Alice") == 26);
    }

    SECTION("Remove key") {
        ht.insert("Alice", 25);
        ht.insert("Bob", 30);
        
        ht.remove("Alice");
        REQUIRE(ht.getSize() == 1);
        REQUIRE(ht.contains("Alice") == false);
        REQUIRE_THROWS_AS(ht.get("Alice"), std::out_of_range);
        
        REQUIRE(ht.get("Bob") == 30);
    }

    SECTION("Rehashing (trigger load factor > 0.75)") {
        for (int i = 0; i < 20; ++i) {
            ht.insert("Key" + std::to_string(i), i);
        }
        // Initial capacity is usually small (e.g. 16), 20 inserts should force a rehash.
        REQUIRE(ht.getSize() == 20);
        for (int i = 0; i < 20; ++i) {
            REQUIRE(ht.get("Key" + std::to_string(i)) == i);
        }
    }
    
    SECTION("Clear table and reuse") {
        ht.insert("A", 1);
        ht.insert("B", 2);
        ht.clear();
        REQUIRE(ht.getSize() == 0);
        REQUIRE(ht.isEmpty() == true);
        REQUIRE(ht.contains("A") == false);
        
        // Try inserting after clear
        ht.insert("C", 3);
        REQUIRE(ht.getSize() == 1);
        REQUIRE(ht.get("C") == 3);
    }

    SECTION("Copy constructor and copy assignment") {
        ht.insert("Alice", 25);
        ht.insert("Bob", 30);

        // Copy constructor
        CustomSTL::HashTable<std::string, int> htCopy(ht);
        REQUIRE(htCopy.getSize() == 2);
        REQUIRE(htCopy.get("Alice") == 25);
        REQUIRE(htCopy.get("Bob") == 30);

        // Copy assignment
        CustomSTL::HashTable<std::string, int> htAssign;
        htAssign = ht;
        REQUIRE(htAssign.getSize() == 2);
        REQUIRE(htAssign.get("Alice") == 25);
        REQUIRE(htAssign.get("Bob") == 30);
    }
}
