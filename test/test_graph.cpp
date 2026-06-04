#include "vendor/catch_amalgamated.hpp"
#include "../include/DataStructures/Graph.hpp"
#include <string>

TEST_CASE("Graph basic operations", "[graph]") {
    // Directed graph by default
    CustomSTL::Graph<std::string, int> g;

    SECTION("Add and Remove Vertices") {
        g.addVertex("A");
        g.addVertex("B");
        
        REQUIRE(g.containsVertex("A") == true);
        REQUIRE(g.containsVertex("B") == true);
        REQUIRE(g.containsVertex("C") == false);
        
        g.removeVertex("A");
        REQUIRE(g.containsVertex("A") == false);
    }

    SECTION("Add Edges (Directed)") {
        g.addVertex("A");
        g.addVertex("B");
        g.addVertex("C");
        
        g.addEdge("A", "B", 10);
        g.addEdge("A", "C", 20);
        
        auto neighborsA = g.getNeighbors("A");
        REQUIRE(neighborsA.getSize() == 2);
        
        // B should have no outgoing edges
        auto neighborsB = g.getNeighbors("B");
        REQUIRE(neighborsB.getSize() == 0);
    }
    
    SECTION("Add Edges (Undirected)") {
        CustomSTL::Graph<std::string, int> ug(false); // undirected
        ug.addVertex("A");
        ug.addVertex("B");
        
        ug.addEdge("A", "B", 15);
        
        auto neighborsA = ug.getNeighbors("A");
        REQUIRE(neighborsA.getSize() == 1);
        REQUIRE(neighborsA[0].target == "B");
        REQUIRE(neighborsA[0].weight == 15);
        
        auto neighborsB = ug.getNeighbors("B");
        REQUIRE(neighborsB.getSize() == 1);
        REQUIRE(neighborsB[0].target == "A");
        REQUIRE(neighborsB[0].weight == 15);
    }

    SECTION("Remove Edges") {
        g.addVertex("A");
        g.addVertex("B");
        g.addVertex("C");
        g.addEdge("A", "B", 5);
        g.addEdge("A", "C", 10);
        
        REQUIRE(g.getNeighbors("A").getSize() == 2);
        g.removeEdge("A", "B");
        REQUIRE(g.getNeighbors("A").getSize() == 1); // C is kept
        REQUIRE(g.getNeighbors("A")[0].target == "C");
        
        CustomSTL::Graph<std::string, int> ug2(false); // undirected
        ug2.addVertex("X");
        ug2.addVertex("Y");
        ug2.addEdge("X", "Y", 7);
        ug2.removeEdge("X", "Y");
        REQUIRE(ug2.getNeighbors("X").getSize() == 0);
        REQUIRE(ug2.getNeighbors("Y").getSize() == 0);
    }
    
    SECTION("Vertex removal cleans up incident directed edges") {
        g.addVertex("A");
        g.addVertex("B");
        g.addVertex("C");
        
        g.addEdge("A", "B", 1);
        g.addEdge("B", "C", 2);
        g.addEdge("C", "A", 3);
        
        g.removeVertex("A");
        
        REQUIRE(g.containsVertex("A") == false);
        REQUIRE(g.getNeighbors("C").getSize() == 0); // Edge C -> A should be gone
    }

    SECTION("Vertex properties and exceptions") {
        g.addVertex("A");
        g.addVertex("B");
        
        REQUIRE(g.getVertexCount() == 2);
        auto verts = g.getAllVertices();
        REQUIRE(verts.getSize() == 2);
        
        // Out of range exception
        REQUIRE_THROWS_AS(g.getNeighbors("Z"), std::out_of_range);
        
        // Remove non-existent edge/vertex should do nothing, no crash
        g.removeEdge("A", "Z");
        g.removeEdge("Z", "A");
        g.removeVertex("Z");
    }
}
