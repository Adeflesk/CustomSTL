#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/Heap.hpp"
#include <functional>

TEST_CASE("Heap (MaxHeap by default)", "[heap]") {
    CustomSTL::Heap<int> heap;

    SECTION("Initial state is empty") {
        REQUIRE(heap.getSize() == 0);
        REQUIRE(heap.isEmpty() == true);
    }

    SECTION("Push and Pop maintains MaxHeap property") {
        heap.push(10);
        heap.push(30);
        heap.push(20);
        heap.push(5);

        REQUIRE(heap.getSize() == 4);
        REQUIRE(heap.peek() == 30);
        
        heap.pop();
        REQUIRE(heap.getSize() == 3);
        REQUIRE(heap.peek() == 20);

        heap.pop();
        REQUIRE(heap.peek() == 10);

        heap.pop();
        REQUIRE(heap.peek() == 5);

        heap.pop();
        REQUIRE(heap.isEmpty() == true);
    }

    SECTION("Pop on empty throws") {
        REQUIRE_THROWS_AS(heap.pop(), std::out_of_range);
        REQUIRE_THROWS_AS(heap.peek(), std::out_of_range);
    }
}

TEST_CASE("Heap (MinHeap via Comparator)", "[heap]") {
    CustomSTL::Heap<int, std::greater<int>> minHeap;

    SECTION("Push and Pop maintains MinHeap property") {
        minHeap.push(10);
        minHeap.push(30);
        minHeap.push(20);
        minHeap.push(5);

        REQUIRE(minHeap.getSize() == 4);
        REQUIRE(minHeap.peek() == 5);
        
        minHeap.pop();
        REQUIRE(minHeap.getSize() == 3);
        REQUIRE(minHeap.peek() == 10);

        minHeap.pop();
        REQUIRE(minHeap.peek() == 20);

        minHeap.pop();
        REQUIRE(minHeap.peek() == 30);

        minHeap.pop();
        REQUIRE(minHeap.isEmpty() == true);
    }
}
