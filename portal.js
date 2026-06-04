const metadata = {
    vector: {
        title: "Vector Container",
        timeComplexity: "O(1) Access / O(1) Amortized Insert",
        timeBadge: "badge-o1",
        spaceComplexity: "O(N)",
        spaceBadge: "badge-on",
        animFile: "animations/linear.html",
        headerFile: "include/DataStructures/Vector.hpp",
        testFile: "test/test_vector.cpp",
        description: "CustomSTL::Vector is a dynamic array backed by contiguous uninitialized raw storage. It uses placement-new to construct elements on demand. Includes bounds-checked indexing, constexpr status getters, shrink_to_fit(), and copy-and-swap exception safety. Iterators are supported via raw pointers.",
        warning: "Reallocations during push_back() or grow() invalidate all existing iterators, pointers, and references pointing into the Vector."
    },
    singly_linked_list: {
        title: "Singly Linked List",
        timeComplexity: "O(1) Insert / O(N) Access & Search",
        timeBadge: "badge-o1",
        spaceComplexity: "O(N)",
        spaceBadge: "badge-on",
        animFile: "animations/singly_linked_list.html",
        headerFile: "include/DataStructures/SinglyLinkedList.hpp",
        testFile: "test/test_singlylinkedlist.cpp",
        description: "CustomSTL::SinglyLinkedList is a singly linked list maintaining head and tail pointers. Elements are allocated in independent heap nodes. Features standard-compliant Forward Iterators with full iterator traits, copy-and-swap assignment, and move semantics.",
        warning: "Accessing elements on an empty list throws std::out_of_range. Deleting nodes does not invalidate iterators to other items."
    },
    doubly_linked_list: {
        title: "Doubly Linked List",
        timeComplexity: "O(1) Insert & Delete / O(N) Access",
        timeBadge: "badge-o1",
        spaceComplexity: "O(N)",
        spaceBadge: "badge-on",
        animFile: "animations/doubly_linked_list.html",
        headerFile: "include/DataStructures/DoublyLinkedList.hpp",
        testFile: "test/test_doublylinkedlist.cpp",
        description: "CustomSTL::DoublyLinkedList is a bidirectional list. Nodes link to both successor and predecessor nodes. Elements can be traversed forward and backward. Implements Bidirectional Iterators with full traits, copy-and-swap safety, and move semantics.",
        warning: "Calling front() or back() on an empty list throws std::out_of_range. Decrementing the end() iterator (nullptr) leads to undefined behavior."
    },
    stack: {
        title: "Stack Adapter",
        timeComplexity: "O(1) Push / O(1) Pop",
        timeBadge: "badge-o1",
        spaceComplexity: "O(N)",
        spaceBadge: "badge-on",
        animFile: "animations/stack.html",
        headerFile: "include/DataStructures/Stack.hpp",
        testFile: "test/test_stack_queue.cpp",
        description: "CustomSTL::Stack is a container adapter providing LIFO (Last-In, First-Out) semantics. By default, it wraps CustomSTL::Vector, using push_back/pop_back for constant-time stack operations. Features a strong exception-safe noexcept swap.",
        warning: "Popping or calling top() on an empty stack throws std::out_of_range."
    },
    queue: {
        title: "Queue Adapter",
        timeComplexity: "O(1) Enqueue / O(1) Dequeue",
        timeBadge: "badge-o1",
        spaceComplexity: "O(N)",
        spaceBadge: "badge-on",
        animFile: "animations/queue.html",
        headerFile: "include/DataStructures/Queue.hpp",
        testFile: "test/test_stack_queue.cpp",
        description: "CustomSTL::Queue is a container adapter providing FIFO (First-In, First-Out) semantics. By default, it wraps CustomSTL::SinglyLinkedList, appending to the tail and popping from the head in O(1) constant time. Features a noexcept swap.",
        warning: "Popping or calling front() on an empty queue throws std::out_of_range."
    },
    bst: {
        title: "Binary Search Tree",
        timeComplexity: "O(log N) Average / O(N) Worst Case",
        timeBadge: "badge-ologn",
        spaceComplexity: "O(N)",
        spaceBadge: "badge-on",
        animFile: "animations/bst.html",
        headerFile: "include/DataStructures/BST.hpp",
        testFile: "test/test_bst.cpp",
        description: "CustomSTL::BST is a standard ordered Binary Search Tree template. Supports insert, remove, and search. Recursively clones nodes during copy construction and utilizes copy-and-swap assignment. Move ctor/assignment are supported.",
        warning: "This is a plain BST and does not balance itself. Inserting pre-sorted data results in a degenerate tree with O(N) linear operations."
    },
    hashtable: {
        title: "Hash Table",
        timeComplexity: "O(1) Average Lookup, Insert, & Remove",
        timeBadge: "badge-o1",
        spaceComplexity: "O(N)",
        spaceBadge: "badge-on",
        animFile: "animations/hashtable.html",
        headerFile: "include/DataStructures/HashTable.hpp",
        testFile: "test/test_hashtable.cpp",
        description: "CustomSTL::HashTable is a chaining hash table using buckets of SinglyLinkedList. Automatically doubles capacity and rehashes when the load factor exceeds 0.75. Features safe handling of zero-capacity initialization, copy ctor, copy assignment, and move semantics.",
        warning: "Hash collisions can degrade individual operations to O(N) in worst-case scenarios. Accessing non-existent keys throws std::out_of_range."
    },
    heap: {
        title: "Binary Heap",
        timeComplexity: "O(log N) Push & Pop / O(1) Peek",
        timeBadge: "badge-ologn",
        spaceComplexity: "O(N)",
        spaceBadge: "badge-on",
        animFile: "animations/heap.html",
        headerFile: "include/DataStructures/Heap.hpp",
        testFile: "test/test_heap.cpp",
        description: "CustomSTL::Heap is a binary heap implemented as a flat Vector. Accepts a template comparator, enabling it to act as either a MinHeap or MaxHeap. It is the primary priority queue structure in Dijkstra's algorithm.",
        warning: "Because the heap is backed by a Vector, push operations causing vector reallocation invalidate all existing pointers and references to heap elements."
    },
    graph: {
        title: "Graph Representation",
        timeComplexity: "O(1) Vertex & Edge Add / O(V + E) Remove",
        timeBadge: "badge-o1",
        spaceComplexity: "O(V + E)",
        spaceBadge: "badge-on",
        animFile: "animations/dijkstra.html", // Representation matches the visual setup of Dijkstra
        headerFile: "include/DataStructures/Graph.hpp",
        testFile: "test/test_graph.cpp",
        description: "CustomSTL::Graph represents a mathematical graph using an Adjacency List mapped via CustomSTL::HashTable. It can represent both directed and undirected graphs (configured in the constructor).",
        warning: "Removing a vertex is an O(V + E) operation as it must scan all other adjacency vectors to prune edges pointing to the deleted vertex."
    },
    bfs: {
        title: "Breadth-First Search (BFS)",
        timeComplexity: "O(V + E)",
        timeBadge: "badge-on",
        spaceComplexity: "O(V)",
        spaceBadge: "badge-on",
        animFile: "animations/bfs.html",
        headerFile: "include/Algorithms/GraphAlgorithms.hpp",
        testFile: "test/test_graph_algorithms.cpp",
        description: "Breadth-First Search (BFS) is a graph traversal algorithm that explores nodes layer-by-layer. It utilizes CustomSTL::Queue to keep track of frontier nodes and CustomSTL::HashTable to record visited vertices.",
        warning: "Requires a valid start node present in the graph; returns an empty traversal list otherwise."
    },
    dfs: {
        title: "Depth-First Search (DFS)",
        timeComplexity: "O(V + E)",
        timeBadge: "badge-on",
        spaceComplexity: "O(V)",
        spaceBadge: "badge-on",
        animFile: "animations/dfs.html",
        headerFile: "include/Algorithms/GraphAlgorithms.hpp",
        testFile: "test/test_graph_algorithms.cpp",
        description: "Depth-First Search (DFS) is a graph traversal algorithm that explores deep along each branch before backtracking. It utilizes CustomSTL::Stack (simulating recursive backtracking) and CustomSTL::HashTable to record visited vertices.",
        warning: "Traverses edges in the order they were inserted; graph topology and edge ordering determine traversal sequence."
    },
    dijkstra: {
        title: "Dijkstra's Shortest Path",
        timeComplexity: "O((V + E) log V)",
        timeBadge: "badge-ologn",
        spaceComplexity: "O(V)",
        spaceBadge: "badge-on",
        animFile: "animations/dijkstra.html",
        headerFile: "include/Algorithms/GraphAlgorithms.hpp",
        testFile: "test/test_graph_algorithms.cpp",
        description: "Dijkstra's Algorithm finds the shortest path from a source vertex to all other reachable vertices in a weighted graph. It uses a custom Compare function and CustomSTL::Heap as a MinHeap priority queue to relax edges greedily.",
        warning: "Requires edge weights to be non-negative. Negative weights violate the greedy assumption and can produce incorrect results."
    },
    bubble: {
        title: "Bubble Sort",
        timeComplexity: "O(N^2) Avg/Worst / O(N) Best",
        timeBadge: "badge-on2",
        spaceComplexity: "O(1)",
        spaceBadge: "badge-o1",
        animFile: "animations/bubble.html",
        headerFile: "include/Algorithms/Sorting.hpp",
        testFile: "test/test_sorting.cpp",
        description: "Bubble Sort is a simple sorting algorithm that repeatedly steps through the vector, compares adjacent elements, and swaps them if they are in the wrong order. Features an early exit optimization if a pass completes without swaps.",
        warning: "Due to O(N^2) worst-case comparisons, Bubble Sort should not be used on large vectors."
    },
    selection: {
        title: "Selection Sort",
        timeComplexity: "O(N^2) All Cases",
        timeBadge: "badge-on2",
        spaceComplexity: "O(1)",
        spaceBadge: "badge-o1",
        animFile: "animations/selection.html",
        headerFile: "include/Algorithms/Sorting.hpp",
        testFile: "test/test_sorting.cpp",
        description: "Selection Sort sorts an array by repeatedly finding the minimum element from the unsorted part and putting it at the beginning. It makes exactly O(N) swaps, but performs O(N^2) comparisons in all cases.",
        warning: "This sort is not stable (swapping can change the relative order of identical elements) and is slow for large inputs."
    },
    merge: {
        title: "Merge Sort",
        timeComplexity: "O(N log N) All Cases",
        timeBadge: "badge-ologn",
        spaceComplexity: "O(N)",
        spaceBadge: "badge-on",
        animFile: "animations/merge.html",
        headerFile: "include/Algorithms/Sorting.hpp",
        testFile: "test/test_sorting.cpp",
        description: "Merge Sort is a stable, divide-and-conquer sorting algorithm. It recursively splits the Vector into halves, sorts them, and merges them using temporary helper arrays.",
        warning: "Requires extra memory allocations equal to the size of the array, making it less memory-efficient than in-place sorts like Quick Sort."
    },
    quick: {
        title: "Quick Sort",
        timeComplexity: "O(N log N) Avg / O(N^2) Worst",
        timeBadge: "badge-ologn",
        spaceComplexity: "O(log N)",
        spaceBadge: "badge-ologn",
        animFile: "animations/quick.html",
        headerFile: "include/Algorithms/Sorting.hpp",
        testFile: "test/test_sorting.cpp",
        description: "Quick Sort is an in-place sorting algorithm. It uses a divide-and-conquer partition scheme. Features median-of-three pivot selection to prevent worst-case O(N^2) behavior on already sorted input.",
        warning: "This sorting implementation is unstable and recursion depth could be high on large inputs without tail-call optimization."
    },
    linear: {
        title: "Linear Search",
        timeComplexity: "O(N) Worst Case",
        timeBadge: "badge-on",
        spaceComplexity: "O(1)",
        spaceBadge: "badge-o1",
        animFile: "animations/linear.html",
        headerFile: "include/Algorithms/Searching.hpp",
        testFile: "test/test_searching.cpp",
        description: "Linear Search checks every element of the Vector sequentially from start to end until a match is found or the collection is exhausted. It operates on unsorted data.",
        warning: "Highly inefficient for large search spaces compared to binary search or hash-based lookups."
    },
    binary: {
        title: "Binary Search",
        timeComplexity: "O(log N) Worst Case",
        timeBadge: "badge-ologn",
        spaceComplexity: "O(1)",
        spaceBadge: "badge-o1",
        animFile: "animations/binary.html",
        headerFile: "include/Algorithms/Searching.hpp",
        testFile: "test/test_searching.cpp",
        description: "Binary Search is an efficient interval-halving search algorithm that works on a sorted Vector. It repeatedly compares the target with the middle element and narrows the range.",
        warning: "Requires the underlying Vector to be strictly sorted. Feeding an unsorted Vector produces undefined/incorrect search results."
    }
};

let currentTarget = null;
let activeTab = "header"; // "header" or "test"

// DOM Elements
const mainTitle = document.getElementById("main-title");
const dashboardView = document.getElementById("dashboard-view");
const contentView = document.getElementById("content-view");
const navItems = document.querySelectorAll(".nav-item");

const animFrame = document.getElementById("anim-frame");
const visualizerHeader = document.getElementById("visualizer-header");
const windowPath = document.getElementById("window-path");
const btnRestart = document.getElementById("btn-restart");

const infoTime = document.getElementById("info-time-complexity");
const infoSpace = document.getElementById("info-space-complexity");
const infoDescription = document.getElementById("info-description-text");
const infoWarningBox = document.getElementById("info-warning-box");
const infoWarningText = document.getElementById("info-warning-text");

const codeTabHeader = document.getElementById("tab-header");
const codeTabTest = document.getElementById("tab-test");
const codeBlock = document.getElementById("code-block");
const codeLoader = document.getElementById("code-loader");
const corsFallbackView = document.getElementById("cors-fallback-view");

// Navigation routing handler
function navigateTo(target) {
    // Reset active tab states in navigation
    navItems.forEach(item => {
        if (item.getAttribute("data-target") === target) {
            item.classList.add("active");
        } else {
            item.classList.remove("active");
        }
    });

    if (target === "dashboard") {
        mainTitle.innerText = "Developer Hub & Dashboard";
        dashboardView.style.display = "block";
        contentView.style.display = "none";
        currentTarget = null;
        animFrame.src = "";
    } else {
        currentTarget = target;
        const data = metadata[target];
        if (!data) return;

        mainTitle.innerText = data.title;
        dashboardView.style.display = "none";
        contentView.style.display = "block";

        // Setup Visualizer Frame
        animFrame.src = data.animFile;
        visualizerHeader.innerText = `${data.title} Visualizer`;
        windowPath.innerText = data.animFile;

        // Setup Complexity & Info Card
        infoTime.innerText = data.timeComplexity;
        infoTime.className = `info-badge ${data.timeBadge}`;
        infoSpace.innerText = data.spaceComplexity;
        infoSpace.className = `info-badge ${data.spaceBadge}`;
        infoDescription.innerText = data.description;

        if (data.warning) {
            infoWarningText.innerText = data.warning;
            infoWarningBox.style.display = "block";
        } else {
            infoWarningBox.style.display = "none";
        }

        // Setup and load code files
        updateTabHeaders(data);
        loadCodeFile();
    }
}

// Update Tab label names based on current file paths
function updateTabHeaders(data) {
    const headerName = data.headerFile.split("/").pop();
    const testName = data.testFile.split("/").pop();
    codeTabHeader.innerText = headerName;
    codeTabTest.innerText = testName;
}

// Fetch and load target source file
async function loadCodeFile() {
    if (!currentTarget) return;
    const data = metadata[currentTarget];
    const filePath = activeTab === "header" ? data.headerFile : data.testFile;

    // Show loading state
    codeLoader.classList.add("active");
    corsFallbackView.style.display = "none";
    codeBlock.parentElement.style.display = "block";
    codeBlock.className = "language-cpp";
    codeBlock.textContent = `// Loading ${filePath}...`;
    Prism.highlightElement(codeBlock);

    try {
        const response = await fetch(filePath);
        if (response.status === 200) {
            const content = await response.text();
            codeBlock.textContent = content;
            Prism.highlightElement(codeBlock);
        } else {
            throw new Error(`Invalid status: ${response.status}`);
        }
    } catch (err) {
        console.error("CORS Block or file read error:", err);
        // Show CORS warning UI
        codeBlock.parentElement.style.display = "none";
        corsFallbackView.style.display = "flex";
    } finally {
        codeLoader.classList.remove("active");
    }
}

// Event Listeners
navItems.forEach(item => {
    item.addEventListener("click", () => {
        const target = item.getAttribute("data-target");
        navigateTo(target);
    });
});

btnRestart.addEventListener("click", () => {
    animFrame.contentWindow.location.reload();
});

codeTabHeader.addEventListener("click", () => {
    if (activeTab !== "header") {
        activeTab = "header";
        codeTabHeader.classList.add("active");
        codeTabTest.classList.remove("active");
        loadCodeFile();
    }
});

codeTabTest.addEventListener("click", () => {
    if (activeTab !== "test") {
        activeTab = "test";
        codeTabTest.classList.add("active");
        codeTabHeader.classList.remove("active");
        loadCodeFile();
    }
});

// Initialize on Dashboard
navigateTo("dashboard");
