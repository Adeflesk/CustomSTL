#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/DoublyLinkedList.hpp"

TEST_CASE("DoublyLinkedList basic operations", "[doublylinkedlist]") {
    CustomSTL::DoublyLinkedList<int> list;

    SECTION("Initial state is empty") {
        REQUIRE(list.getSize() == 0);
        REQUIRE(list.isEmpty() == true);
    }

    SECTION("Push front and back") {
        list.push_front(1);
        list.push_back(2);
        list.push_front(0);

        REQUIRE(list.getSize() == 3);
        REQUIRE(list.front() == 0);
        REQUIRE(list.back() == 2);
    }
    
    SECTION("Pop front and back") {
        list.push_back(10);
        list.push_back(20);
        list.push_back(30);
        
        list.pop_front();
        REQUIRE(list.front() == 20);
        REQUIRE(list.getSize() == 2);
        
        list.pop_back();
        REQUIRE(list.back() == 20);
        REQUIRE(list.getSize() == 1);
        
        list.pop_back();
        REQUIRE(list.isEmpty() == true);
        
        // Pop on empty should throw
        REQUIRE_THROWS_AS(list.pop_front(), std::out_of_range);
        REQUIRE_THROWS_AS(list.pop_back(), std::out_of_range);
    }
    
    SECTION("Clear list") {
        list.push_back(1);
        list.push_back(2);
        list.clear();
        REQUIRE(list.getSize() == 0);
        REQUIRE(list.isEmpty() == true);
    }

    SECTION("Iterator traversal") {
        list.push_back(10);
        list.push_back(20);
        list.push_back(30);

        auto it = list.begin();
        REQUIRE(*it == 10);
        
        ++it;
        REQUIRE(*it == 20);
        
        auto it_post = it++;
        REQUIRE(*it_post == 20);
        REQUIRE(*it == 30);
        
        --it;
        REQUIRE(*it == 20);
        
        auto it_post_dec = it--;
        REQUIRE(*it_post_dec == 20);
        REQUIRE(*it == 10);
        
        // range-based for loop
        int sum = 0;
        for (auto val : list) {
            sum += val;
        }
        REQUIRE(sum == 60);

        // Const iterator
        const auto& constList = list;
        sum = 0;
        for (auto it2 = constList.begin(); it2 != constList.end(); ++it2) {
            sum += *it2;
        }
        REQUIRE(sum == 60);
    }
}
