#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/SinglyLinkedList.hpp"

TEST_CASE("SinglyLinkedList basic operations", "[singlylinkedlist]") {
    CustomSTL::SinglyLinkedList<int> list;

    SECTION("Initial state is empty") {
        REQUIRE(list.getSize() == 0);
        REQUIRE(list.isEmpty() == true);
    }

    SECTION("Push front elements") {
        list.push_front(1);
        list.push_front(2);
        list.push_front(3);

        REQUIRE(list.getSize() == 3);
        REQUIRE(list.isEmpty() == false);
        // List should be: 3 -> 2 -> 1
    }

    SECTION("Push back elements") {
        list.push_back(1);
        list.push_back(2);
        list.push_back(3);

        REQUIRE(list.getSize() == 3);
        // List should be: 1 -> 2 -> 3
    }
    
    SECTION("Pop front elements") {
        list.push_back(10);
        list.push_back(20);
        
        list.pop_front();
        REQUIRE(list.getSize() == 1);
        
        list.pop_front();
        REQUIRE(list.getSize() == 0);
        REQUIRE(list.isEmpty() == true);
        
        // Pop on empty should throw
        REQUIRE_THROWS_AS(list.pop_front(), std::out_of_range);
    }
    
    SECTION("Clear list") {
        list.push_back(1);
        list.push_back(2);
        list.clear();
        REQUIRE(list.getSize() == 0);
        REQUIRE(list.isEmpty() == true);
    }
}
