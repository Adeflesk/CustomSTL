#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/Stack.hpp"
#include "../include/DataStructures/Queue.hpp"
#include "../include/DataStructures/DoublyLinkedList.hpp"

TEST_CASE("Stack basic operations", "[stack]") {
    CustomSTL::Stack<int> stack;

    SECTION("Initial state is empty") {
        REQUIRE(stack.getSize() == 0);
        REQUIRE(stack.isEmpty() == true);
    }

    SECTION("Push and Pop (LIFO)") {
        stack.push(1);
        stack.push(2);
        stack.push(3);

        REQUIRE(stack.getSize() == 3);
        REQUIRE(stack.top() == 3);
        
        stack.pop();
        REQUIRE(stack.top() == 2);
        REQUIRE(stack.getSize() == 2);
        
        stack.pop();
        REQUIRE(stack.top() == 1);
        
        stack.pop();
        REQUIRE(stack.isEmpty() == true);
    }
    
    SECTION("Exceptions on empty stack") {
        REQUIRE_THROWS_AS(stack.top(), std::out_of_range);
        REQUIRE_THROWS_AS(stack.pop(), std::out_of_range);
    }
}

TEST_CASE("Queue basic operations", "[queue]") {
    CustomSTL::Queue<int> queue;

    SECTION("Initial state is empty") {
        REQUIRE(queue.getSize() == 0);
        REQUIRE(queue.isEmpty() == true);
    }

    SECTION("Push and Pop (FIFO)") {
        queue.push(1);
        queue.push(2);
        queue.push(3);

        REQUIRE(queue.getSize() == 3);
        REQUIRE(queue.front() == 1);
        
        queue.pop();
        REQUIRE(queue.front() == 2);
        REQUIRE(queue.getSize() == 2);
        
        queue.pop();
        REQUIRE(queue.front() == 3);
        
        queue.pop();
        REQUIRE(queue.isEmpty() == true);
    }
    
    SECTION("Exceptions on empty queue") {
        REQUIRE_THROWS_AS(queue.front(), std::out_of_range);
        REQUIRE_THROWS_AS(queue.pop(), std::out_of_range);
    }
}

TEST_CASE("Queue with DoublyLinkedList", "[queue][dll]") {
    // We can back the queue with any container that supports push_back, pop_front, front, getSize, isEmpty
    CustomSTL::Queue<int, CustomSTL::DoublyLinkedList<int>> queue;
    queue.push(10);
    queue.push(20);
    REQUIRE(queue.front() == 10);
    queue.pop();
    REQUIRE(queue.front() == 20);
}
