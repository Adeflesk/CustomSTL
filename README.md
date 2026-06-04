# CustomSTL

CustomSTL is a lightweight, educational implementation of standard data structures and algorithms in C++ from scratch. The goal of this project is to provide clean, readable, and efficient implementations of foundational computer science concepts, serving as both a learning resource and a customizable template library.

## Project Structure

```
CustomSTL/
├── include/           # Header files containing template implementations
│   ├── DataStructures/
│   │   └── Vector.hpp # Dynamic array implementation
│   ├── Algorithms/
│   │   ├── Sorting.hpp
│   │   └── Searching.hpp
├── test/              # Unit tests and executable test runners
│   └── test.cpp       # Basic entry point for testing (to be expanded)
├── README.md          # Project overview
└── DESIGN.md          # Architecture and design decisions
```

## Features Roadmap

### 1. Data Structures
- [x] **Vector** (Dynamic Array)
- [ ] **LinkedList** (Singly and Doubly Linked)
- [ ] **Stack & Queue** (LIFO and FIFO structures)
- [ ] **HashTable** (Unordered Map/Set)
- [ ] **Trees** (Binary Search Tree, AVL Tree, Red-Black Tree)
- [ ] **Graphs** (Adjacency List and Matrix representations)
- [ ] **Heap** (Min-Heap and Max-Heap / Priority Queue)

### 2. Sorting Algorithms
- [ ] Bubble Sort
- [ ] Insertion Sort
- [ ] Selection Sort
- [ ] Merge Sort
- [ ] Quick Sort
- [ ] Heap Sort

### 3. Searching Algorithms
- [ ] Linear Search
- [ ] Binary Search
- [ ] Depth-First Search (DFS)
- [ ] Breadth-First Search (BFS)

## Building and Running

Since this project relies heavily on C++ templates, most of the implementation resides in the header files (`include/`). To test the implementations, compile the test driver files:

```bash
g++ -std=c++17 -o test test.cpp
./test
```

## Usage

Include the desired header file in your project and use the `CustomSTL` namespace:

```cpp
#include "include/Vector.hpp"

int main() {
    CustomSTL::Vector<int> vec;
    vec.push_back(10);
    vec.push_back(20);
    return 0;
}
```

## Contributing
Feel free to open issues or pull requests to add new algorithms, optimize existing ones, or improve testing.
