#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/Graph.hpp"
#include "../include/Algorithms/GraphAlgorithms.hpp"
#include <string>

TEST_CASE("Graph Traversals", "[graph_algo]") {
    CustomSTL::Graph<std::string, int> g(false); // undirected for simple traversal tests
    g.addEdge("A", "B");
    g.addEdge("A", "C");
    g.addEdge("B", "D");
    g.addEdge("C", "E");

    SECTION("BFS Traversal") {
        auto bfs_result = CustomSTL::GraphAlgorithms::BFS(g, std::string("A"));
        REQUIRE(bfs_result.getSize() == 5);
        REQUIRE(bfs_result[0] == "A");
        // Neighbors of A are B and C, so they should be next, then D and E.
        // We know A is first. The order of B/C depends on the hash map ordering.
        bool hasB = (bfs_result[1] == "B" || bfs_result[2] == "B");
        bool hasC = (bfs_result[1] == "C" || bfs_result[2] == "C");
        REQUIRE(hasB);
        REQUIRE(hasC);
    }

    SECTION("DFS Traversal") {
        auto dfs_result = CustomSTL::GraphAlgorithms::DFS(g, std::string("A"));
        REQUIRE(dfs_result.getSize() == 5);
        REQUIRE(dfs_result[0] == "A");
        // DFS goes deep first.
    }
}

TEST_CASE("Dijkstra's Shortest Path", "[graph_algo]") {
    CustomSTL::Graph<std::string, int> g(true); // directed
    g.addEdge("A", "B", 4);
    g.addEdge("A", "C", 2);
    g.addEdge("C", "B", 1); // Shorter path to B is A -> C -> B (cost 3)
    g.addEdge("B", "D", 5);
    g.addEdge("C", "D", 8);
    g.addEdge("C", "E", 10);
    g.addEdge("D", "E", 2); // Shorter path to E is A -> C -> B -> D -> E (cost 3+5+2 = 10)

    SECTION("Calculates shortest paths correctly") {
        auto distances = CustomSTL::GraphAlgorithms::Dijkstra(g, std::string("A"));
        
        REQUIRE(distances.contains("A") == true);
        REQUIRE(distances.get("A") == 0);
        
        REQUIRE(distances.contains("B") == true);
        REQUIRE(distances.get("B") == 3); // 2 + 1
        
        REQUIRE(distances.contains("C") == true);
        REQUIRE(distances.get("C") == 2);
        
        REQUIRE(distances.contains("D") == true);
        REQUIRE(distances.get("D") == 8); // A->C->B->D (2+1+5 = 8)
        
        REQUIRE(distances.contains("E") == true);
        REQUIRE(distances.get("E") == 10); // A->C->B->D->E (8+2 = 10), which matches A->C->E (2+10=12 is worse)
    }

    SECTION("Unreachable node") {
        g.addVertex("F"); // Disconnected
        auto distances = CustomSTL::GraphAlgorithms::Dijkstra(g, std::string("A"));
        REQUIRE(distances.contains("F") == false);
    }
}
