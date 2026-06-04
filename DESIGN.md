# CustomSTL Design Document

This document outlines the architectural decisions, coding standards, and implementation strategy for the CustomSTL project.

## 1. Core Objectives
- **Educational Value**: Code should be well-commented and easy to understand.
- **Performance**: Implementations should strive for optimal time and space complexity comparable to the standard C++ library (STL).
- **Flexibility**: Use C++ templates extensively to allow data structures and algorithms to operate on generic data types.
- **Safety**: Provide mechanisms for bounds checking and basic exception handling (e.g., throwing `std::out_of_range`).

## 2. Namespace
All code must be encapsulated within the `CustomSTL` namespace to prevent name collisions with the standard library (`std`).

```cpp
namespace CustomSTL {
    // Data structures and algorithms go here
}
```

## 3. Implementation Strategy

### Data Structures
- **Templates**: All data structures will be implemented as template classes (e.g., `template <typename T> class Vector`).
- **Memory Management**: Manual memory management using `new` and `delete` will be used initially to understand underlying allocations. In future iterations, allocators or smart pointers may be introduced.
- **Rule of Three/Five**: Since we manage dynamic memory, classes must explicitly define or delete the destructor, copy constructor, and copy assignment operator to prevent shallow copy issues. Move semantics (Rule of Five) should be implemented for performance.

### Algorithms
- **Generic Programming**: Algorithms should be implemented as template functions.
- **Iterators vs. Pointers**: Initially, algorithms will operate on generic arrays (pointers and sizes). Eventually, we will introduce custom iterators to allow algorithms to operate seamlessly across all CustomSTL data structures.

## 4. Directory Layout

To keep the project organized as it scales, we will divide the `include/` directory into submodules:

- `include/DataStructures/`: Contains `Vector.hpp`, `LinkedList.hpp`, `Map.hpp`, etc.
- `include/Algorithms/`: Contains `Sorting.hpp`, `Searching.hpp`, `GraphAlgos.hpp`.
- `include/Iterators/`: Base classes and utility structures for iterators.

## 5. Testing and Validation
- **Current Approach**: Manual testing inside `test.cpp`.
- **Future Approach**: Integrate a lightweight C++ testing framework (e.g., GoogleTest or Catch2) for automated unit testing.
- Tests should cover:
  - Base functionality (push, pop, insert, delete).
  - Edge cases (empty structures, large inputs).
  - Exception throwing (out of bounds).
  - Memory leak checks (using tools like Valgrind or AddressSanitizer).

## 6. Roadmap Details

### Phase 1: Foundational Structures (Current)
- `Vector` implementation (complete).
- Linear and Binary Search.
- Basic sorting algorithms (Insertion, Bubble, Selection).

### Phase 2: Advanced Structures
- Linked Lists (Singly and Doubly).
- Stacks and Queues (backed by Vector and LinkedList).
- Advanced Sorting (Merge, Quick).

### Phase 3: Trees and Hashing
- Binary Search Trees.
- Hash Tables.
- Heap structures.

### Phase 4: Graphs
- Adjacency Map/List representations.
- DFS and BFS traversals.
- Shortest path algorithms (Dijkstra's).
